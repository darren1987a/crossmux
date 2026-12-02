import re
import sys
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "scripts"))
from gen_i18n import parse_builtin_langs, parse_yaml_file


class WaveshareTraditionalChineseTest(unittest.TestCase):
    def test_locale_is_opt_in(self):
        codes = ["EN", "PL", "ZH_CN", "ZH_TW"]
        self.assertEqual(parse_builtin_langs("all,-ZH_TW", codes), {"EN", "PL", "ZH_CN"})
        self.assertEqual(parse_builtin_langs("EN,ZH_TW", codes), {"EN", "ZH_TW"})
        with self.assertRaises(ValueError):
            parse_builtin_langs("all,-ZH_HK", codes)

    def test_all_translation_keys_and_format_parameters_are_present(self):
        directory = ROOT / "lib/I18n/translations"
        english = parse_yaml_file(str(directory / "english.yaml"))
        traditional = parse_yaml_file(str(directory / "chinese-traditional.yaml"))
        self.assertEqual(traditional["_bcp47"], "zh-TW")
        self.assertEqual(set(english), set(traditional))

        printf = re.compile(r"%(?:%|[-+ #0]*[0-9]*(?:\.[0-9]+)?(?:hh|ll|[hlLzjt])?[diuoxXfFeEgGaAcsp])")
        for key in english:
            if key.startswith("STR_"):
                self.assertEqual(printf.findall(english[key]), printf.findall(traditional[key]), key)

    def test_builtin_fonts_cover_the_interface(self):
        directory = ROOT / "lib/EpdFont/builtinFonts/zh_tw"
        header = (directory / "notosans_cjk_common_intervals.h").read_text(encoding="utf-8")
        intervals = re.findall(r"\{\s*(0x[\dA-F]+),\s*(0x[\dA-F]+),\s*0x[\dA-F]+\s*\}", header)
        coverage = {codepoint for start, end in intervals for codepoint in range(int(start, 16), int(end, 16) + 1)}
        strings = parse_yaml_file(str(ROOT / "lib/I18n/translations/chinese-traditional.yaml"))
        missing = {char for text in strings.values() for char in text
                   if 0x3400 <= ord(char) <= 0x9FFF and ord(char) not in coverage}
        self.assertFalse(missing, "Missing ideographs: " + "".join(sorted(missing)))
        for size in (8, 10, 12):
            header = (directory / f"notosans_cjk_{size}.h").read_text(encoding="utf-8")
            self.assertIn("notosans_cjk_commonIntervals,", header)


if __name__ == "__main__":
    unittest.main()
