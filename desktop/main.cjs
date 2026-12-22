const { app, BrowserWindow, shell, session } = require('electron');
const path = require('node:path');
const feedback = 'https://github.com/manga-pannel-130/Hours-Of-Hold-em/issues/new';
let game;
if (process.platform === 'linux') app.setDesktopName('hours-of-holdem.desktop');

function openGame() {
  game = new BrowserWindow({
    width: 1280, height: 800, minWidth: 640, minHeight: 400,
    title: 'Hours Of Hold’em', backgroundColor: '#110e0f',
    icon: path.join(__dirname, 'owl.png'),
    webPreferences: { sandbox: true, contextIsolation: true, nodeIntegration: false,
      autoplayPolicy: 'no-user-gesture-required' }
  });
  game.removeMenu();
  const view = game.webContents;
  view.on('will-navigate', event => event.preventDefault());
  view.setWindowOpenHandler(({url}) => {
    if (url === feedback) shell.openExternal(feedback);
    return {action: 'deny'};
  });
  view.on('before-input-event', (event, key) => {
    if (key.type !== 'keyDown' || key.isAutoRepeat) return;
    if (key.key === 'F11' || (key.alt && key.key === 'Enter')) {
      event.preventDefault();
      game.setFullScreen(!game.isFullScreen());
    }
    if (key.key === 'Escape' && game.isFullScreen()) game.setFullScreen(false);
  });
  game.on('closed', () => { game = null; });
  game.loadFile(path.join(__dirname, 'HoursOfHoldem.html'));
}

if (!app.requestSingleInstanceLock()) app.quit();
else {
  app.on('second-instance', () => {
    if (game?.isMinimized()) game.restore();
    game?.focus();
  });
  app.whenReady().then(() => {
    session.defaultSession.setPermissionRequestHandler((_view, _permission, reply) => reply(false));
    openGame();
    app.on('activate', () => { if (!game) openGame(); });
  });
  app.on('window-all-closed', () => app.quit());
}
