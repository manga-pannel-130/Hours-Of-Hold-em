#!/bin/sh
set -eu
clang++ --target=wasm32 -std=c++17 -ffreestanding -fno-builtin -O3 -c engine.cpp -o engine.wasm
"${TSC:-tsc}" --strict --target es2020 ui.ts
node test.cjs
node - <<'JS'
const fs=require('fs'),read=f=>fs.readFileSync(f,'utf8');
let src=read('index.template');
for(const [token,file] of Object.entries({OWL:'owl.png',WASMBYTES:'engine.wasm',CAST:'cast.png',ROOM:'room.png',CHIP:'chip.png'})) src=src.replace(token,()=>fs.readFileSync(file).toString('base64'));
fs.writeFileSync('HoursOfHoldem.html',src.replace('RUNTIME',()=>read('runtime.js')).replace('UICONTENT',()=>read('lounge.js')+'\n'+read('ui.js')));
JS
node smoke.cjs
