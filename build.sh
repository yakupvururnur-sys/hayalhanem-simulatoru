#!/bin/bash
# Kullanım: ./build.sh [ışık örnek sayısı]  (sayı verilirse ışık yeniden hesaplanır)
set -e; cd "$(dirname "$0")"; mkdir -p build
if [ -n "$1" ] || [ ! -f build/lm0.ppm ]; then clang++ -O3 -march=native -ffast-math -std=c++17 tools/bake.cpp -o build/bake -lpthread; ./build/bake "${1:-36}"; fi
clang++ --target=wasm32 -O3 -ffast-math -std=c++17 -nostdlib -fno-exceptions -fno-rtti -fno-threadsafe-statics -mbulk-memory -fvisibility=hidden -Wl,--no-entry -Wl,--allow-undefined -Wl,--export-dynamic -Wl,-z,stack-size=1048576 -Wl,--strip-all src/game.cpp -o build/game.wasm
python3 - <<'P'
import base64,io
from PIL import Image
b=lambda d:base64.b64encode(d).decode()
o={'wasm':b(open('build/game.wasm','rb').read()),'probe':b(open('build/probe.bin','rb').read())}
for k in[f'lm{i}'for i in range(6)]+[f'ln{i}'for i in range(6)]:
    s=io.BytesIO();im=Image.open(f'build/{k}.'+('ppm'if k[1]=='m'else'pgm')).convert('RGB');im.save(s,'WEBP',lossless=True,method=4);o[k]=b(s.getvalue())
o['campus']=b(open('web/campus.jpg','rb').read())
open('assets.js','w').write('// build.sh üretir\nconst ASSETS={'+',\n'.join(f'{k}:"{v}"' for k,v in o.items())+'};\n')
P
if [ -f v2/oda.bin ]; then C2=$(grep -o 'clang++ --target.*' build.sh | head -1 | sed 's#-o build/game.wasm#-DV2 -o build/game2.wasm#'); eval "$C2"; python3 -c "
import base64,re
s=open('assets.js').read();w=base64.b64encode(open('build/game2.wasm','rb').read()).decode();s=re.sub(r'wasm:\"[^\"]*\"',lambda m:'v2:1,wasm:\"'+w+'\"',s,count=1);open('v2/assets.js','w').write(s)"; cp web/index.html web/shell.js v2/; H=$(cat v2/oda.bin v2/ek.bin v2/insan.bin v2/shell.js v2/assets.js | md5sum | cut -c1-8); sed -i "s/v2:1,/v2:1,v:'$H',/" v2/assets.js; sed -i "s/assets.js\"/assets.js?$H\"/;s/shell.js\"/shell.js?$H\"/" v2/index.html; fi
cp web/index.html web/shell.js .; touch .nojekyll; ls -la assets.js build/game.wasm
