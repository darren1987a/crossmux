<footer class="site-footer">
  <div class="footer-inner">
    <div class="footer-main">
      <div class="footer-brand"><a class="brand-link" href="/"><img class="brand-logo" src="/assets/crosspoint-icon.svg" alt="" width="28" height="28" />CrossMux</a><p>社区维护的阅读固件，支持阅读与轻量应用。</p></div>
      <nav class="footer-project"><span class="footer-label">项目</span><a href="https://github.com/0x1abin/crossmux/releases" target="_blank" rel="noopener noreferrer">固件发布</a><a href="https://github.com/0x1abin/crossmux" target="_blank" rel="noopener noreferrer">GitHub</a></nav>
    </div>
    <div class="footer-bottom"><span>CrossMux 基于 MIT 许可证开源。</span><span>由社区构建，为社区服务。</span></div>
  </div>
</footer>
<dialog id="webMessageDialog" class="web-dialog" aria-labelledby="webDialogTitle" aria-describedby="webDialogMessage">
  <form method="dialog">
    <h2 id="webDialogTitle"></h2>
    <p id="webDialogMessage"></p>
    <div class="web-dialog-actions">
      <button id="webDialogCancel" value="cancel">取消</button>
      <button id="webDialogConfirm" value="confirm">确定</button>
    </div>
  </form>
</dialog>
<div id="webToast" class="toast" role="status" aria-live="polite"></div>
<script>
const webMessageDialog = document.getElementById('webMessageDialog');
const webDialogTitle = document.getElementById('webDialogTitle');
const webDialogMessage = document.getElementById('webDialogMessage');
const webDialogCancel = document.getElementById('webDialogCancel');
const webDialogConfirm = document.getElementById('webDialogConfirm');
let webDialogQueue = Promise.resolve();

function showWebDialog(title, message, confirm) {
  const result = webDialogQueue.then(() => new Promise(resolve => {
    webDialogTitle.textContent = title;
    webDialogMessage.textContent = String(message);
    webDialogCancel.hidden = !confirm;
    webDialogConfirm.textContent = confirm ? '确认' : '确定';
    webMessageDialog.returnValue = '';
    webMessageDialog.addEventListener('close', () => {
      resolve(webMessageDialog.returnValue === 'confirm');
    }, { once: true });
    webMessageDialog.showModal();
  }));
  webDialogQueue = result.then(() => undefined, () => undefined);
  return result;
}

function showWebAlert(message) {
  return showWebDialog('提示', message, false).then(() => undefined);
}

function showWebConfirm(message) {
  return showWebDialog('确认操作', message, true);
}

const webServerErrors = new Map([
  ['Invalid path', '路径无效'],
  ['Invalid folder name', '文件夹名称无效'],
  ['Invalid file name', '文件名无效'],
  ['Folder already exists', '文件夹已存在'],
  ['Target already exists', '目标已存在'],
  ['Item not found', '找不到项目'],
  ['Destination not found', '找不到目标文件夹'],
  ['Cannot move protected item', '无法移动受保护的项目'],
  ['Cannot move into protected folder', '无法移入受保护的文件夹'],
  ['Cannot rename protected item', '无法重命名受保护的项目'],
  ['Cannot create protected item', '无法建立受保护的项目'],
  ['Failed to create folder', '无法建立文件夹'],
  ['Failed to rename file', '无法重命名文件'],
  ['Failed to move file', '无法移动文件'],
  ['SSID is required', '请输入 Wi-Fi 网络名称'],
  ['Cannot add network (limit reached)', '已达到 Wi-Fi 网络数量上限'],
  ['Cannot add server (limit reached)', '已达到服务器数量上限'],
  ['Invalid custom HTTP header', '自定义 HTTP 请求头无效']
]);

function showableWebError(message, fallback) {
  const detail = String(message ?? '').trim();
  const translated = webServerErrors.get(detail);
  if (translated) return translated;
  if (detail) console.error(detail);
  return fallback;
}

const webToast = document.getElementById('webToast');
let webToastTimeout;

function showWebToast(message, isError) {
  clearTimeout(webToastTimeout);
  webToast.textContent = message;
  webToast.className = 'toast' + (isError ? ' error' : '');
  webToast.style.display = 'block';
  webToastTimeout = setTimeout(() => { webToast.style.display = 'none'; }, 4000);
}
</script>
