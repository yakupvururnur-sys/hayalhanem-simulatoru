# Hayalhanem Simülatörü (örnek sahne)

C++ ile yazılmış, WebAssembly ve WebGL 2 ile tarayıcıda çalışan 3D yönetim oyunu. Oyun motoru kullanılmadı.

- `src/`: oyun, bina ve gölgelendiriciler
- `tools/bake.cpp`: ışığı önceden hesaplayan araç
- `web/`: sayfa, tablet arayüzü, dokunmatik kumanda
- `./build.sh`: derler; `./build.sh 260` ışığı da yeniden hesaplar

GitHub Pages: Settings > Pages > Deploy from a branch > main, / (root).
