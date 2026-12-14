# Restorano mini apskaitos sistema

C++ programa pusryčių užsakymams: nuskaito meniu iš `menu.txt`, leidžia pasirinkti patiekalus ir porcijas, apskaičiuoja sąskaitą su 21 % PVM, parodo ją ekrane ir įrašo į `receipt.txt`.

## Kompiliavimas ir paleidimas

```
g++ -std=c++17 -o restoranas main.cpp
./restoranas
```

`menu.txt` turi būti aplanke, iš kurio paleidžiama programa. Formatas: `pavadinimas,kaina` (viena eilutė – vienas patiekalas).

## Failai

- `main.cpp` – programos kodas
- `menu.txt` – pusryčių meniu
- `receipt.txt` – sąskaitos pavyzdys
