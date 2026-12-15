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


def midpoint(a, b):
    return tuple((abs(x + y) // 2) * (-1 if x + y < 0 else 1)
                 for x, y in zip(a[:3], b[:3]))


def reference(points):
    result = [points[0]]

    def divide(a, b, c, depth):
        if depth == 2:
            result.append(b)
            return
        left = (*midpoint(b, a), -1)
        right = (*midpoint(c, b), -1)
        middle = (*midpoint(right, left), b[3])
        divide(a, left, middle, depth + 1)
        result.append(middle)
        divide(middle, right, c, depth + 1)

    for i in range(1, len(points) - 1):
        left = (*midpoint(points[i], points[i - 1]), -1)
        right = (*midpoint(points[i + 1], points[i]), -1)
        result.append(left)
        divide(left, points[i], right, 0)
    if len(points) >= 3:
        result.append(right)
    result.append(points[-1])
    return result


@unittest.skipUnless(sys.platform.startswith("linux") and shutil.which("cc"),
                     "native 64-bit C compiler required")
class CameraSplineTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        build = ROOT / "local/build"
        build.mkdir(parents=True, exist_ok=True)
        cls.temp = tempfile.TemporaryDirectory(prefix="camera-spline-test-", dir=build)
        library = Path(cls.temp.name) / "spline.so"
        sources = []
        for suffix in ("CreateSplineFromPath", "SubdividePathCurve", "GetMidPoint"):
            row = dict(source_path="src/main/camera_effects.c", name="iGameCameraScriptedCam" + suffix)
            source = library.parent / (source_units.stem(row) + ".c")
            source.write_bytes(source_units.contents(row))
            sources.append(source)
        subprocess.run(
            ["cc", "-O2", "-shared", "-fPIC", "-fsanitize=undefined",
             "-fno-sanitize-recover=all", "-I", str(ROOT / "include"),
             *sources, "-o", str(library)], check=True)
        cls.library = ctypes.CDLL(str(library))
        cls.function = cls.library.iGameCameraScriptedCamCreateSplineFromPath
        cls.function.argtypes = [ctypes.c_void_p, ctypes.c_int32, ctypes.c_void_p, ctypes.c_void_p]
        cls.function.restype = None

    @classmethod
    def tearDownClass(cls):
        cls.temp.cleanup()

    def test_guarded_paths_cover_all_caller_counts(self):
        import struct

        edge = (-32768, -32767, -1, 0, 1, 32766, 32767)
        for count in range(1, 18):
            with self.subTest(count=count):
                points = [tuple(edge[(i + j + count) % len(edge)] for j in range(4))
                          for i in range(count)]
                packed = b"".join(struct.pack("<4h", *point) for point in points)
                expected = b"".join(struct.pack("<4h", *point) for point in reference(points))
                mappings = [mmap.mmap(-1, size) for size in (176, 1040, 48)]
                buffers = [(ctypes.c_char * size).from_buffer(mapping)
                           for mapping, size in zip(mappings, (176, 1040, 48))]
                try:
                    self.assertTrue(all(ctypes.addressof(buffer) > 0xFFFFFFFF for buffer in buffers))
                    before = b"\xA5" * 18 + packed + b"\xA5" * (158 - len(packed))
                    buffers[0].raw = before
                    buffers[1].raw = b"\xB6" * 1040
                    buffers[2].raw = b"\xC7" * 48
                    self.function(ctypes.addressof(buffers[0]) + 18, count,
                                  ctypes.addressof(buffers[1]) + 18,
                                  ctypes.addressof(buffers[2]) + 16)
                    self.assertEqual(buffers[0].raw, before)
                    self.assertEqual(buffers[1].raw,
                                     b"\xB6" * 18 + expected + b"\xB6" * (1022 - len(expected)))
                    self.assertEqual(buffers[2].raw,
                                     b"\xC7" * 16 + struct.pack("<i", len(expected) // 8) + b"\xC7" * 28)
                    if count == 17:
                        self.assertEqual(len(expected), 984)
                finally:
                    buffers.clear()
                    for mapping in mappings:
                        mapping.close()

    def test_midpoint_stages_overlapping_inputs_before_writing(self):
        function = self.library.iGameCameraScriptedCamGetMidPoint
        function.argtypes = [ctypes.c_void_p, ctypes.c_void_p, ctypes.c_void_p]
        function.restype = None
        values = (ctypes.c_int16 * 7)(-3, 0, -1, 2, -32767, 32766, -11)
        base = ctypes.addressof(values)
        function(base, base + 2, base + 2)
        self.assertEqual(list(values), [-3, -1, 0, 0, -32767, 32766, -11])


if __name__ == "__main__":
    unittest.main()
