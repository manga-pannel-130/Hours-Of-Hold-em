# Hours Of Hold’em desktop

The Electron client ships the offline game from web/HoursOfHoldem.html. The existing C++ desktop prototype remains independent. The desktop profile stores its own guest balance, name and audio preference. Feedback opens the project's GitHub Issues page in the default browser.

Extract the full archive first. Launch HoursOfHoldem.exe on Windows, Hours Of Holdem.app on macOS or ./HoursOfHoldem on Linux. F11 or Alt+Enter toggles fullscreen. Escape exits fullscreen.

## Build

From desktop/ on Linux or macOS with Node 26, npm, tar and zip installed, run:

```sh
npm ci --ignore-scripts
for platform in linux win32 darwin; do
  for arch in x64 arm64; do
    npm run build -- "$platform" "$arch" || exit 1
  done
done
(cd dist && sha256sum *.zip *.tar.gz > SHA256SUMS)
```

Build the web game first if its source has changed. Electron Packager downloads the pinned runtime or uses an existing directory of verified release ZIPs supplied in ELECTRON_ZIP_DIR. Building Mac targets on Linux requires rcodesign on PATH. On macOS the build uses codesign. The dist directory holds itch.io upload candidates. Use separate channels for each OS and architecture.

These builds are for testing. Windows builds are unsigned. Mac builds use ad hoc signing and lack notarization. Test on native hardware and complete release signing before a public rollout. Linux needs a compatible glibc desktop environment with Chromium dependencies and sandbox support. The packaging dependencies include a plist parser advisory. Only process trusted runtime bundles. No build dependencies are shipped inside the game application archive.

## Linux launcher

Extract the archive to a permanent folder, open that folder in a terminal and run `sh install-launcher.sh`. The game appears as **Hours Of Hold’em** in the application launcher. If you move the folder, run the script again. The launcher uses the owl icon bundled with the game.
