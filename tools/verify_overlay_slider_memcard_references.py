#!/usr/bin/env python3
"""Pin SF3 cross-build slider and movie card-stop bodies as reference evidence."""

import argparse
import hashlib
import struct
from pathlib import Path


MENU = {
    "retail": {
        "MENU.OVL": ("59c51285dd19a05aa4c69b41f9f7bceb6c90128726be2dac40437fdb2b4c8f97", 0x1B8C, "64425c15e93b471ae0b8523859cdea49bff20c2a15ab9da2ec640b88ce8eb1b5", 0x1CB4, "356d1eb3b2492d8f8602d9a7166b0ebb9cf7a59758f1563f333b6a3b464ff75a"),
        "MENU2.OVL": ("c3415698e5ff16808f728dd360cf342e1a1ea4b6f5776cbc226ec627ccc76292", 0x1B2C, "f19c29e21e2780d28a3318eb12aa75b93472f5ac4a9c06395923f6eaec644a0f", 0x1C54, "356d1eb3b2492d8f8602d9a7166b0ebb9cf7a59758f1563f333b6a3b464ff75a"),
    },
    "august": {
        "MENU.OVL": ("480bdb247ebc48b96f0f080e35bfc157df76c791ed4c6217188898fe1b11f467", 0x1BA8, "d1876cc6548344704cb507ea8c8a876bff8d855d1a2908d4c187f4f58a1b4fda", 0x1CD0, "d43de2f50d6e5b1256522474345cafcb01a968ce83962e24dade865695cacee9"),
        "MENU2.OVL": ("76e4e2c62b1adee996fbee2d3f248e4b4894a2325ab4ec1a10d838b2b420a1cd", 0x1B48, "35a97cea5bbdb57dd5b596a82e791d5f4e4c35e0f25ed7a654d68e170cfee172", 0x1C70, "d43de2f50d6e5b1256522474345cafcb01a968ce83962e24dade865695cacee9"),
    },
    "october": {
        "MENU.OVL": ("7585016d452ab31d965368b5472b313757c82ca82e602a7cfaf82916838c10fc", 0x1B8C, "0cb0583bc552eede8762ce5657c8113cb6e925ea35bdda2c25d1e02b2ca1426e", 0x1CB4, "80a1f8a58fc8317a7d205b924061c60da2dda28c9009796b51de13da1d2a0251"),
        "MENU2.OVL": ("b1866543d642ffb3f8c171e45fcea769a0a2d2bd427792137ffbc51700573829", 0x1B2C, "e2055661df54a421c464f2efcfab9ba7f222c89844e4000d9022d026151d01db", 0x1C54, "80a1f8a58fc8317a7d205b924061c60da2dda28c9009796b51de13da1d2a0251"),
    },
    "demo_ntsc": {
        "MENU.OVL": ("6d05574d7b8d2d62b28aa706930a1662c7fd874f375657a9d4725408abf60d9e", 0x1BA4, "af61d1133e2168faccffca2c6b8de71986a611a818a3026e64dd2ccb0bba32eb", 0x1CCC, "1874d5a548cd2ac7cc266274f6360f97b03a0efeaa91d0571f68805579a735d7"),
        "MENU2.OVL": ("a8302b9b54d01d4c28e440ac5166df4fd7f63e454587251712a694096b5062b2", 0x1B44, "6afa5927a82775d075ee1785783ca662856573c6fa696e34390fc96797c8b6cb", 0x1C6C, "1874d5a548cd2ac7cc266274f6360f97b03a0efeaa91d0571f68805579a735d7"),
    },
    "demo_pal_s": {
        "MENU.OVL": ("db2101cc1aaa9a3d5738f57c8ba599078341eee15d425b37d8ea71794fbb9b29", 0x1B84, "80233cfdfda38f09b4e7b87f1a457e347f7bb14069c8ff6f9cf12f1848a3d2c1", 0x1CAC, "1f410adcf923d9bfe38f926bcbc24a66424e9cb90661bbe46da35c3d83fd8183"),
        "MENU2.OVL": ("85a2de9edf425ede8aa5a0cbb61e3a72db58dbff7aeb5c2aa1184f3f6e9e3343", 0x1B24, "e7f16d880618d877bba2e47a551b6efe039b60c98b588c89375aaf23703199ea", 0x1C4C, "1f410adcf923d9bfe38f926bcbc24a66424e9cb90661bbe46da35c3d83fd8183"),
    },
}
MOVIE = {
    "retail": ("6efbb6baaefadb8aec9553df10dc1f3189a79585c099f108ea3a5850cbd3161c", 0x1960, "37be561bfeb004a9bd4be3f2bf88ea9aaa9f0dbf83dc97093472c4dca081c53a"),
    "august": ("6b44afcc6a1d44ee0ec541e380bbbaf9b3cf8f1715e1ffe0d379100f632f6537", 0x19AC, "a2661dceb2ba0fdc1da8c8835ecdf9ee1b5307de7a4d37bc334607747c6a9cec"),
    "october": ("091e83f07ee281efc0799eb5a10da4ecc3f3700713af9ac568cb999c774988d0", 0x1960, "dcb2c357a0620f08a7b4462b5fb513da6c7b1232a1344edf0d3f8c40064d5ac2"),
}


def sha(data):
    return hashlib.sha256(data).hexdigest()


def check_body(data, offset, size, expected_hash, reference, relocation_words):
    body = data[offset:offset + size]
    if len(body) != size or sha(body) != expected_hash:
        raise ValueError(f"Body differs at +0x{offset:X}")
    words = struct.unpack(f"<{size // 4}I", body)
    if reference is not None and any(words[i] != reference[i] for i in range(len(words))
                                     if i not in relocation_words):
        raise ValueError(f"Fixed instructions differ at +0x{offset:X}")
    return words


def verify(root):
    select_ref = delete_ref = movie_ref = None
    for build, files in MENU.items():
        for name, (file_hash, select_off, select_hash, delete_off, delete_hash) in files.items():
            data = (root / build / "extracted/BIN" / name).read_bytes()
            if sha(data) != file_hash:
                raise ValueError(f"{build} {name} identity changed")
            select = check_body(data, select_off, 164, select_hash, select_ref, {12, 34})
            delete = check_body(data, delete_off, 144, delete_hash, delete_ref, {7, 10, 16, 22, 28})
            select_ref = select_ref or select
            delete_ref = delete_ref or delete
            print(f"{build} {name}: select +0x{select_off:X}; delete +0x{delete_off:X}")
    for build, (file_hash, offset, body_hash) in MOVIE.items():
        data = (root / build / "extracted/BIN/MOVIE.OVL").read_bytes()
        if sha(data) != file_hash:
            raise ValueError(f"{build} MOVIE.OVL identity changed")
        movie = check_body(data, offset, 64, body_hash, movie_ref, {1, 2, 8, 10})
        movie_ref = movie_ref or movie
        print(f"{build} MOVIE.OVL: MemCardStop +0x{offset:X}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--analysis-root", type=Path, required=True)
    args = parser.parse_args()
    verify(args.analysis_root)


if __name__ == "__main__":
    main()
