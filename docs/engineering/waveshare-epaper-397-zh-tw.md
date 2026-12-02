# Waveshare 3.97 吋電子紙繁體中文韌體

此分支以 CrossMux `27d5481` 為基底，`waveshare_epaper_397_zh_tw` 專供 Waveshare ESP32-S3-ePaper-3.97。選單、檔案傳輸網頁和新安裝的內建使用手冊支援台灣繁體中文。首次開機預選繁體中文，語言選單也保留 English。microSD 上若有這個建置未內建的舊語言設定，啟動時會改用繁體中文。第三方外掛、書名、書籍內容與網路服務資料依各自來源顯示。

## 編譯

從 GitHub 遞迴取得 submodules，然後執行下列指令。Windows 可先在終端機設定 `PYTHONIOENCODING=utf-8`，讓建置器能列印語言清單。

```sh
python -m pip install pioarduino==6.2.0 -r scripts/requirements.txt
pio run -e waveshare_epaper_397_zh_tw
```

如果 pioarduino 使用獨立的 PlatformIO `penv` 執行建置腳本，也請在該環境安裝 `opencc-python-reimplemented==0.1.7`。

編譯輸出位於 `.pio/build/waveshare_epaper_397_zh_tw/`。從其他韌體首次改刷時，先保留原始 Flash 備份，並使用此板的完整分段燒錄流程。 [Waveshare 板型筆記](waveshare-epaper-397.md) · [CrossMux 燒錄說明](../../README.md#install-firmware)

如果板上已使用本板的 CrossMux 分割區，把 `firmware.bin` 放入 microSD，再從「設定 → 系統 → SD 卡韌體更新」選取。使用這個分支的建置檔更新，可繼續使用繁體中文介面。

## 翻譯與字型

- 裝置上的字串在 `lib/I18n/translations/chinese-traditional.yaml`。修改文字時保留英語來源的格式參數和前後空白。
- 燒錄版的瀏覽器頁面由原有中文 HTML 在建置時轉成 `zh-TW`，包含網頁內含的選單。內建手冊來源在 `docs/user-guide/zh-TW.xhtml`。
- 若新增中文字，請重新產生並驗證 8、10、12 pt 內建備援字型。執行下列指令前請安裝 `freetype-py` 和 `fonttools`，並下載 Noto Sans CJK TC 2.004 的原始 OTF。產生器會核對原始字型的 SHA-256。 [Noto 官方字型](https://github.com/notofonts/noto-cjk/blob/Sans2.004/Sans/OTF/TraditionalChinese/NotoSansCJKtc-Regular.otf)

```sh
python lib/EpdFont/scripts/build-tw-builtin-fonts.py NotoSansCJKtc-Regular.otf
python scripts/gen_i18n.py --strip-unused --builtin-langs EN,ZH_TW
```

內建字型的字元集用於選單及少量閱讀備援。閱讀繁中手冊、EPUB 或 TXT 時，請在 microSD 裝入完整繁中 `.cpfont` 字族，再從「設定 → 閱讀器 → 閱讀字型」選取。
