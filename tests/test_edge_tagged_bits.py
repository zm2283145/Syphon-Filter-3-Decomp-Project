import ctypes
import mmap
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import source_units  # noqa: E402


@unittest.skipUnless(sys.platform.startswith("linux") and shutil.which("cc"),
                     "native 64-bit C compiler required")
class EdgeTaggedBitsTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        build = ROOT / "local/build"
        build.mkdir(parents=True, exist_ok=True)
        cls.temp = tempfile.TemporaryDirectory(prefix="edge-tagged-bits-test-", dir=build)
        fixture = Path(cls.temp.name) / "fixture.c"
        (fixture.parent / "i_friendly_gobj_handle_edges.c").write_bytes(source_units.contents(
            dict(source_path="src/main/edge.c", name="iFriendlyGobjHandleEdges")))
        fixture.write_text(r"""
#include <assert.h>
#include <stdlib.h>
#include "i_friendly_gobj_handle_edges.c"

int32_t mEdgeConstrainInfo[4];
static SfHeGobj *expected_gobj;
static SfHeEdges *expected_edges;
static SfHeEdge *expected_edge;
static uint8_t *expected_friendly;
static int32_t expected_radius;
static int calls;

/* Recording boundaries isolate the real caller's bit test, not provider behavior. */
void iEdgeListUpdateMovingEdgePositions(SfHeEdges *edges)
{
    assert(edges == expected_edges && calls++ == 0);
}
SfHeEdge *iEdgeFind(SfHeGobj *gobj, uint8_t *friendly, SfHeEdges *edges)
{
    assert(gobj == expected_gobj && friendly == expected_friendly);
    assert(edges == expected_edges && calls++ == 1);
    return expected_edge;
}
uint8_t iEdgeValidate(SfHeEdge *edge, uint8_t *friendly, SfHeEdges *edges)
{
    assert(edge == expected_edge && friendly == expected_friendly);
    assert(edges == expected_edges && calls++ == 2);
    return 1;
}
void CollisionGobj2ConstrainingEdge(uint8_t *gobj, int32_t radius, int32_t hand_radius,
                                   int32_t *info, int32_t *edge, int32_t *edge_line,
                                   uint8_t *free_a, uint8_t *free_b, int32_t *box)
{
    assert(gobj == (uint8_t *)expected_gobj && radius == expected_edges->radius);
    assert(radius == 0x12345678);
    assert(hand_radius == expected_radius && info == mEdgeConstrainInfo);
    assert(edge == (int32_t *)expected_edge && (uint8_t *)edge_line == (uint8_t *)edge + 32);
    assert(calls++ == 3 && box != NULL);
    *free_a = 1;
    *free_b = 1;
}
uint8_t iEdgeCheckYRange(SfHeEdge *edge, int32_t *box, uint8_t *friendly, SfHeEdges *edges)
{
    (void)edge; (void)box; (void)friendly; (void)edges;
    abort();
}
void probe(uint8_t *bits, int32_t tag, int32_t set)
{
    SfHeGobj gobj = {0};
    SfHeEdges edges = {0};
    SfHeEdge edge = {0};
    uint8_t friendly[1];

    assert(sizeof(uintptr_t) == 8 && (uintptr_t)bits > UINT32_MAX);
    assert(((uintptr_t)bits & 3) == 0 && tag >= 0 && tag <= 3);
    gobj.bits = bits + tag;
    edges.radius = 0x12345678;
    edges.mode_any = -1;
    edge.flags = 0xA5A5A5A5u;
    expected_gobj = &gobj;
    expected_edges = &edges;
    expected_edge = &edge;
    expected_friendly = friendly;
    expected_radius = set ? 24 : 12;
    calls = 0;
    iFriendlyGobjHandleEdges(&gobj, friendly, &edges);
    assert(calls == 4 && edge.flags == (0xA5A5A5A5u & ~3u));
}
""")
        library = Path(cls.temp.name) / "edge.so"
        subprocess.run(
            ["cc", "-O2", "-shared", "-fPIC", "-Wall", "-Wextra", "-Werror",
             "-fsanitize=undefined", "-fno-sanitize-recover=all",
             "-I", str(ROOT / "include"),
             str(fixture), "-o", str(library)], check=True)
        cls.library = ctypes.CDLL(str(library))
        cls.probe = cls.library.probe
        cls.probe.argtypes = [ctypes.c_void_p, ctypes.c_int32, ctypes.c_int32]
        cls.probe.restype = None

    @classmethod
    def tearDownClass(cls):
        cls.temp.cleanup()

    def test_high_address_tags_select_the_actual_caller_radius(self):
        for tag in range(4):
            for set_bit in (False, True):
                with self.subTest(tag=tag, set_bit=set_bit):
                    mapping = mmap.mmap(-1, 64)
                    buffer = (ctypes.c_char * 64).from_buffer(mapping)
                    try:
                        address = ctypes.addressof(buffer) + 16
                        self.assertGreater(address, 0xFFFFFFFF)
                        contents = bytearray(b"\xB6" * 64)
                        mask = 1 << (1 + 8 * tag)
                        word = 0x55555555 | mask if set_bit else 0xAAAAAAAA & ~mask
                        contents[16:20] = word.to_bytes(4, "little")
                        contents[28 + tag] = 8
                        buffer.raw = bytes(contents)
                        self.probe(address, tag, set_bit)
                        self.assertEqual(buffer.raw, bytes(contents))
                    finally:
                        del buffer
                        mapping.close()


if __name__ == "__main__":
    unittest.main()
