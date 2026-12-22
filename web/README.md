# Hours Of Hold’em

Open HoursOfHoldem.html in a modern browser with WebAssembly and JavaScript enabled. No server or installation needed. For static hosting use index.html as the deployed filename. The artwork, scripts, and WebAssembly are embedded. For a reproducible local development build use Clang with the wasm32 target, TypeScript and Node 26, then run sh build.sh. Set TSC to the path of the compiler if needed.

## Scope
Local single-player build. The name and guest bankroll use localStorage when available. File URL storage varies by browser. Leaving mid-hand forfeits committed chips. Use Leave table after a hand. Practice is isolated from the guest wallet. Balances are virtual, non-redeemable, local and editable. A fresh guest starts at 1,000. At zero, practice remains available. No sign-in, real multiplayer, public ranking or ad integration is included. Do not accept client balances as server scores.

The human seat is at the bottom. In heads-up select a rival. In six-player select a level and five distinct characters are randomly drawn to play at that level. All seats start with the same buy-in. The slider and number box set the total wager for this betting round, including previous wagers. There are no action clocks against bots. Level changes the amount of sampling and decision noise. Character ID affects play style. Relative skill levels have not been calibrated in matches.

## Source
- engine.cpp is the freestanding C++17 rules, evaluation, bot simulation and payout module. No STL or external code is required. RNG is for local practice only.
- runtime.js supplies WebAssembly imports for the single translation unit. A compiler change that adds relocations or imports may require a full wasm linker. Run the tests after rebuilding.
- ui.ts handles presentation, device storage and user actions. index.template contains CSS and HTML.
- test.cjs checks five-card frequencies, side pots, short raises, splits and randomized games. smoke.cjs runs bundled scripts with simulated DOM events. It does not measure visual layout or browser compatibility.
- Rebuilds generate ui.js, engine.wasm and the standalone HTML. The old desktop project is independent.
