# MAVN Prevodilac

Kompajler za MAVN (MIPS Assembly Virtual Notation) jezik - projekat za prevođenje jednostavnog assembly-like jezika u MIPS assembly kod sa optimizacijom alokacije registara.

## 📋 Opis projekta

Ovaj projekat implementira kompletan kompajler pipeline koji transformiše MAVN kod u optimizovan MIPS assembly. Kompajler uključuje:

- **Leksička analiza** - tokenizacija ulaznog koda
- **Sintaksna analiza** - parsiranje i kreiranje intermedijarne reprezentacije (IR)
- **Analiza životnog veka** (Liveness Analysis) - određivanje opsega važenja varijabli
- **Graf interferencije** - analiza konflikta između promenljivih
- **Alokacija resursa** - optimalna dodela fizičkih registara

## 🎯 Podržane instrukcije

### Aritmetičke operacije
- `add` - Sabiranje
- `addi` - Sabiranje sa konstantom
- `sub` - Oduzimanje

### Logičke operacije
- `or` - Logičko ILI
- `nor` - Logičko NOR
- `and` - Logičko I

### Memorijske operacije
- `lw` - Load Word
- `sw` - Store Word
- `la` - Load Address
- `li` - Load Immediate

### Kontrola toka
- `b` - Bezuslovan skok
- `bltz` - Skok ako je manje od nule
- `nop` - Nema operacije

## 🏗️ Struktura projekta

```
MarkoVelimirovic063/
├── Constants.h              # Konstante i definicije
├── Types.h                  # Tipovi podataka (TokenType, InstructionType, Regs)
├── Token.h/cpp              # Klasa za rad sa tokenima
├── LexicalAnalysis.h/cpp    # Leksička analiza
├── FiniteStateMachine.h/cpp # FSM za leksičku analizu
├── SyntaxAnalysis.h/cpp     # Sintaksna analiza
├── IR.h/cpp                 # Intermedijarna reprezentacija (Variable, Instruction)
├── LivenessAnalysis.h/cpp   # Analiza životnog veka promenljivih
├── InterferenceGraph.h/cpp  # Graf interferencije i alokacija registara
└── main.cpp                 # Glavna aplikacija
```

## 🔧 Kompajlacija

Projekat je razvijen u Visual Studio 2022 (Platform Toolset v143).

### Korišćenje Visual Studio
1. Otvorite `LexicalAnalysis.sln`
2. Build → Build Solution (Ctrl+Shift+B)
3. Pokreni (F5)

### Korišćenje MSBuild (Command Line)
```bash
msbuild LexicalAnalysis.sln /p:Configuration=Release /p:Platform=Win32
```

## 📝 Primer MAVN koda

```mavn
_mem m1 6;
_mem m2 10;
_reg r1;
_reg r2;
_reg r3;

_func main;
main:
    la r1, m1;
    lw r2, 0(r1);
    addi r3, r2, 5;
    sw r3, 0(r1);
    nop;
```

## 🚀 Upotreba

```cpp
// Postavite putanju do MAVN fajla
string fileName = "path/to/your/file.mavn";

// Kompajler će generisati MIPS assembly fajl
// Output: MIPSfile.s
```

Aplikacija generiše `.s` fajl koji sadrži:
- `.data` sekciju sa memorijskim promenljivim
- `.text` sekciju sa optimizovanim MIPS instrukcijama
- Mapiranje virtuelnih registara na fizičke registre (t0-t3)

## 🧮 Algoritmi

### Liveness Analysis
Implementira iterativni algoritam za analizu životnog veka:
```
out[n] = ∪(s ∈ succ[n]) in[s]
in[n] = use[n] ∪ (out[n] - def[n])
```

### Alokacija registara
- Koristi graph coloring algoritam
- Podržava 4 fizička registra (t0-t3)
- Detekcija nemogućnosti alokacije (register spilling)

## 📊 Interference Matrix

Kompajler generiše matricu interferencije koja prikazuje konflikte između promenljivih:

```
  r0  r1  r2  r3
r0 0   1   0   1
r1 1   0   1   0
r2 0   1   0   1
r3 1   0   1   0
```

## ⚙️ Konfiguracija

U `Constants.h` možete prilagoditi:
- `__REG_NUMBER__` - Broj dostupnih registara (trenutno: 4)
- `__DUMPS__` - Kontrola debug ispisa
- Alignment za ispis

## 📄 Tehnički detalji

- **Jezik:** C++
- **Standard:** C++11 ili noviji
- **Platform:** Windows (Visual Studio)
- **Target:** Win32
- **FSM States:** 51 stanje
- **Podržani karakteri:** 47

## 🎓 Akademski projekat

Autor: **Marko Velimirović**  
Datum: 4.6.2024.  
RA broj: 63/2022

## 📜 Licenca

Ovaj projekat je kreiran u akademske svrhe.

## 🐛 Known Issues

- Putanje u kodu su hard-coded (potrebno prilagoditi za vaš sistem)
- Ograničen broj fizičkih registara (4)
- Podržava samo Win32 platformu

## 🔮 Buduća poboljšanja

- [ ] Cross-platform podrška (Linux, macOS)
- [ ] Konfigurabilan broj registara
- [ ] Argument parsing za input/output fajlove
- [ ] Više optimizacionih prolaza
- [ ] Register spilling implementacija
- [ ] Bolje error reporting
- [ ] Unit testovi

---

*Za više informacija, pogledajte `Dokumentacija Marko Velimirovic.pdf`*