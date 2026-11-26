# 622025012_Dellano-Christo-Loindong_ASD_TR

Dellano Christo Loindong
622025012

**PetStay-C** adalah aplikasi berbasis *Command Line Interface* (CLI) yang ditulis dalam bahasa C untuk mengelola operasional penitipan hewan (*pet hotel*), mencakup autentikasi petugas, pendataan hewan menginap, pengurutan dan pencarian data, manajemen antrean *grooming*, riwayat transaksi dengan fitur pembatalan (*undo*), serta penelusuran peta zona kandang.

daftar fitur
- autentikasi petugas
- manajemen data penitipan
- pengurutan data
    * buble sort berdasarkan lama hari
    * selection sort berdasarkan biaya penitipan
- pencarian data 
    * sequential seacrh berdasarkan nama
    * binary search berdasarkan id
- antrean grooming
- riwayat dan undo transaksi
- peta zona graph

cara kompilasi
gcc -std=c99 src/main.c src/utils.c src/auth.c src/pet.c src/service.c src/bst.c src/graph.c -Iinclude -o app
./app
