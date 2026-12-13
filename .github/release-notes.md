DirSize shows the size of every folder on Windows: a window with a folder tree, a panel beside File Explorer, and "Open with DirSize" in the context menu.
DirSize 顯示 Windows 上每個資料夾的大小：有資料夾樹的獨立視窗、檔案總管旁的面板，以及右鍵選單的「用 DirSize 開啟」。

**New in 0.5.0** / **0.5.0 新增**

- "About DirSize" in the "⋯" menu: the version, the license and a link to the GitHub page, without connecting to the internet.
  「⋯」選單新增「關於 DirSize」：顯示版本、授權和 GitHub 網頁的連結，不需要連網。

**Fixed in 0.4.1** / **0.4.1 修正**

- When you switched back to File Explorer from another window, the panel beside it could stay hidden behind that window. It now comes to the front with File Explorer.
  從別的視窗切回檔案總管時，旁邊的面板可能還被那個視窗蓋住。現在面板會跟著檔案總管一起到前面。

**New in 0.4.0** / **0.4.0 新增**

- "Start the File Explorer panel" in the "⋯" menu, to open the panel again after closing it. It is grayed out while the panel is running.
  「⋯」選單新增「啟動檔案總管面板」，關掉面板之後可以從這裡再打開。面板正在執行時這一項是灰色的。

**New in 0.3.0** / **0.3.0 新增**

- "Check for updates…" in the "⋯" menu. It connects only when you choose it: one request to GitHub for the latest version number (see [Privacy](https://github.com/stan88/DirSize#privacy)).
  「⋯」選單新增「檢查更新…」。只有你選它的時候才會連網：向 GitHub 查詢一次最新的版本號（見[隱私](https://github.com/stan88/DirSize/blob/main/README.zh-TW.md#隱私)）。

**Download** / **下載**

- `DirSize-<version>-setup.exe`: the installer (the window, the File Explorer panel, the context menu and the indexing service). Administrator rights are needed.
  安裝程式（獨立視窗、檔案總管面板、右鍵選單和索引服務），需要系統管理員權限。
- `DirSize-<version>-portable.zip`: `dirsize.exe` only, no installation; without the service it scans folders itself, which is slower.
  只有 `dirsize.exe`，不用安裝；沒有服務時會自己逐目錄掃描，速度比較慢。

Windows 10 version 1809 or later, x64. / Windows 10 1809 以上，x64。

The files are **not code-signed** yet, so Windows shows "Unknown publisher" and SmartScreen may warn.
檔案**還沒有數位簽章**，所以 Windows 會顯示「未知的發行者」，SmartScreen 也可能跳出警告。

Built by GitHub Actions from the tagged source. / 由 GitHub Actions 從這個 tag 的原始碼建置。

**Checking a download** / **檢查下載的檔案**

- `SHA256SUMS.txt` lists the SHA-256 of both files. In PowerShell: `Get-FileHash .\DirSize-<version>-setup.exe`
  `SHA256SUMS.txt` 列出兩個檔案的 SHA-256。在 PowerShell 執行：`Get-FileHash .\DirSize-<version>-setup.exe`
- Each file has a build provenance attestation showing it was built by this repository's workflow. With the [GitHub CLI](https://cli.github.com/): `gh attestation verify DirSize-<version>-setup.exe -R stan88/DirSize`
  每個檔案都有建置來源證明，證明它由這個 repo 的 workflow 建置。用 [GitHub CLI](https://cli.github.com/) 驗證：`gh attestation verify DirSize-<version>-setup.exe -R stan88/DirSize`

[Code signing policy](https://github.com/stan88/DirSize#code-signing-policy) · [Privacy](https://github.com/stan88/DirSize#privacy) / [程式碼簽章政策與隱私](https://github.com/stan88/DirSize/blob/main/README.zh-TW.md)
