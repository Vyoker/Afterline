# Afterline — Sprite v1 (potongan visual board)

Sumber: `media-generation-create-a-new-original-highly-c-0-baecb2bd-7ed7-46fd-a080-1da4c7b7fbd8.webp` (2288x1088), visual board Afterline versi Muse.
Semua PNG kecuali folder `panel/` dan `ui/` berlatar transparan (flood-fill dari tepi crop, lalu trim + padding 4px). Panel dan tombol UI adalah crop utuh tanpa transparansi (wajah tombol gelap + label putih rusak bila latarnya dibuang).

## Catatan jujur
- Ini potongan dari satu gambar board, BUKAN sprite produksi final: sprite animasi hanya sekitar 60-90px, tepinya bisa menyisakan halo gelap tipis, dan pose antar-frame tidak dijamin konsisten untuk animasi mulus.
- Label baris animasi di board tidak sejajar dengan posenya, jadi file dinamai menurut pose visualnya: `jalan-*`, `lari-*`, `jongkok-*`, `melee-1`, `tembak-*`.
- `lingkungan/lampu-jalan-atas.png` hanya bagian atas tiang lampu karena bagian bawahnya tertutup drum di board; `drum-karat-2` dan `semak-2` mepet tepi panel.
- Angka jumlah di sel inventory sengaja tidak ikut dipotong.

Total aset: 91 file. Per kategori: animasi 18, infected 4, item 27, karakter 4, lingkungan 15, panel 3, tile 14, ui 6.

## Manifest
| File | Ukuran (px) | Crop sumber (x1,y1,x2,y2) |
|---|---|---|
| panel/gameplay-kampung.png | 2288x395 | 0,0,2288,395 |
| panel/profil-vyoker.png | 420x590 | 18,395,438,985 |
| panel/interior-rumah.png | 610x250 | 450,735,1060,985 |
| karakter/vyoker-depan.png | 102x267 | 470,445,575,712 |
| karakter/vyoker-samping.png | 86x266 | 588,438,685,712 |
| karakter/vyoker-belakang.png | 99x268 | 692,438,800,712 |
| karakter/vyoker-tiga-perempat.png | 90x267 | 815,438,915,712 |
| animasi/jalan-1.png | 43x90 | 995,418,1065,512 |
| animasi/jalan-2.png | 46x90 | 1068,418,1138,512 |
| animasi/jalan-3.png | 44x89 | 1140,418,1210,512 |
| animasi/jalan-4.png | 45x91 | 1212,418,1282,512 |
| animasi/jalan-5.png | 36x89 | 1284,418,1362,512 |
| animasi/lari-1.png | 53x77 | 995,518,1065,602 |
| animasi/lari-2.png | 61x75 | 1068,518,1138,602 |
| animasi/lari-3.png | 57x74 | 1140,518,1210,602 |
| animasi/lari-4.png | 48x74 | 1212,518,1282,602 |
| animasi/lari-5.png | 42x72 | 1284,518,1362,602 |
| animasi/jongkok-1.png | 53x54 | 995,592,1075,662 |
| animasi/jongkok-2.png | 51x56 | 1085,592,1165,662 |
| animasi/jongkok-3.png | 52x55 | 1175,592,1255,662 |
| animasi/jongkok-4.png | 51x70 | 1265,592,1355,662 |
| animasi/melee-1.png | 73x74 | 995,648,1090,722 |
| animasi/tembak-1.png | 83x74 | 1090,648,1188,722 |
| animasi/tembak-2.png | 75x73 | 1182,648,1270,722 |
| animasi/tembak-3.png | 66x71 | 1272,648,1372,722 |
| infected/infected-pria-kurus.png | 70x200 | 1392,460,1478,665 |
| infected/infected-wanita.png | 66x193 | 1482,472,1568,665 |
| infected/infected-besar.png | 90x205 | 1572,460,1682,665 |
| infected/infected-muda.png | 79x178 | 1682,472,1772,658 |
| item/tas-ransel.png | 62x65 | 1972,452,2052,518 |
| item/medkit.png | 44x56 | 2068,455,2148,512 |
| item/kaleng-makanan.png | 39x54 | 2130,458,2180,515 |
| item/botol-air.png | 31x62 | 2210,456,2250,518 |
| item/tali.png | 69x48 | 1972,535,2058,588 |
| item/senter.png | 90x60 | 2068,532,2158,592 |
| item/pisau-1.png | 51x62 | 2115,530,2175,592 |
| item/pisau-2.png | 47x52 | 2208,528,2270,580 |
| item/linggis.png | 56x57 | 1978,602,2048,662 |
| item/parang.png | 50x57 | 2062,598,2130,662 |
| item/peluru.png | 38x49 | 2130,602,2180,655 |
| item/kaleng-2.png | 36x53 | 2200,602,2242,655 |
| item/tas-kecil.png | 52x50 | 1790,452,1850,502 |
| item/sepatu-atas.png | 52x38 | 1850,452,1910,502 |
| item/rompi.png | 55x50 | 1795,518,1850,568 |
| item/celana-kargo.png | 44x51 | 1790,578,1848,648 |
| item/ransel-abu.png | 52x58 | 1892,532,1952,592 |
| item/sepatu-boots.png | 60x50 | 1835,672,1910,722 |
| item/set-jaket-jeans.png | 63x160 | 1842,502,1930,662 |
| item/kaleng-footer.png | 37x59 | 852,1002,898,1078 |
| item/botol-footer.png | 21x62 | 942,1002,978,1078 |
| item/gulungan-kertas.png | 58x51 | 1002,1012,1068,1072 |
| item/obat-botol.png | 28x60 | 1098,1008,1138,1078 |
| item/pisau-footer.png | 53x64 | 1168,1002,1228,1078 |
| item/pistol.png | 57x44 | 1242,1012,1302,1068 |
| item/kapak.png | 54x63 | 1318,1002,1372,1082 |
| item/linggis-footer.png | 42x59 | 1398,1002,1442,1082 |
| lingkungan/pohon-pisang.png | 104x108 | 1082,758,1212,868 |
| lingkungan/pohon.png | 100x126 | 1212,752,1348,878 |
| lingkungan/semak-1.png | 96x70 | 1352,768,1448,838 |
| lingkungan/rumput.png | 110x65 | 1452,772,1562,838 |
| lingkungan/semak-2.png | 66x70 | 1562,768,1628,838 |
| lingkungan/pagar-beton.png | 129x80 | 1082,852,1248,932 |
| lingkungan/gerbang.png | 72x69 | 1245,852,1372,938 |
| lingkungan/tiang-lampu-kayu.png | 38x65 | 1372,848,1462,932 |
| lingkungan/tanaman-liar.png | 100x70 | 1462,852,1562,922 |
| lingkungan/lampu-jalan-atas.png | 62x82 | 1558,838,1622,920 |
| lingkungan/gerobak.png | 75x72 | 1082,912,1188,988 |
| lingkungan/bangku-kayu.png | 83x57 | 1198,928,1302,988 |
| lingkungan/drum-biru.png | 48x62 | 1318,925,1388,988 |
| lingkungan/drum-karat-1.png | 30x63 | 1448,925,1518,988 |
| lingkungan/drum-karat-2.png | 19x63 | 1578,925,1628,988 |
| tile/atap-genteng.png | 104x69 | 1648,762,1788,832 |
| tile/lantai-beton-1.png | 77x64 | 1792,762,1912,828 |
| tile/lantai-beton-2.png | 120x59 | 1918,762,2038,828 |
| tile/lantai-ubin.png | 126x70 | 2042,752,2168,828 |
| tile/tanah-rumput.png | 77x69 | 2172,758,2272,832 |
| tile/dinding-jendela-1.png | 119x104 | 1642,812,1788,918 |
| tile/dinding-jendela-2.png | 99x103 | 1788,812,1918,918 |
| tile/dinding-polos.png | 126x104 | 1922,812,2048,918 |
| tile/pintu-kayu.png | 64x106 | 2048,812,2112,918 |
| tile/pintu-biru.png | 45x75 | 2112,812,2178,888 |
| tile/pagar-tile.png | 89x75 | 1642,912,1788,988 |
| tile/pagar-besi.png | 102x76 | 1788,912,1918,988 |
| tile/gerbang-besi.png | 129x76 | 1918,912,2052,988 |
| tile/pos-jaga.png | 117x106 | 2128,882,2272,988 |
| ui/tombol-peta.png | 102x96 | 10,992,112,1088 |
| ui/tombol-crafting.png | 116x96 | 122,992,238,1088 |
| ui/tombol-skill.png | 94x96 | 248,992,342,1088 |
| ui/tombol-quest.png | 96x96 | 352,992,448,1088 |
| ui/tombol-pengaturan.png | 120x96 | 458,992,578,1088 |
| ui/tombol-keluar.png | 94x96 | 588,992,682,1088 |
