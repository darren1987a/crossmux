"""PlatformIO hook shared by firmware and simulator; stdlib only."""
import runpy
import sys
from pathlib import Path

Import("env")

root = Path(env.subst("$PROJECT_DIR"))
sys.path.insert(0, str(root / 'scripts'))
generator = runpy.run_path(str(root / 'scripts/generate_userguide_epub.py'))
chinese_locale = 'zh-TW' if env.GetProjectOption('custom_traditional_chinese_assets', 'no') == 'yes' else 'zh-CN'
generator['build_bundled'](root / 'docs/user-guide', root / 'build/user-guide',
                           root / 'src/util/UserGuide.generated.h', chinese_locale)
