# HwReg – typisierter Registerzugriff aus dem SVD

`svd2hwreg.py` erzeugt aus der SVD von ST (`svd/STM32H533.svd`, Apache-2.0) pro Peripherie einen C++20-Header unter `Common/HwReg/stm32h533/`. Die Basis-Templates liegen in `Common/HwReg/HwReg.hpp`.

```cpp
#include "HwReg/stm32h533/rcc.hpp"
using rcc = hw::rcc;

hwreg::modify(rcc::CR::HSEBYP::Set, rcc::CR::HSEEXT::Digital);  // ein Read-Modify-Write
hwreg::waitUntil(rcc::CR::HSERDY::Set);
constexpr auto divr = rcc::PLL1DIVR::PLL1N::val(100) | rcc::PLL1DIVR::PLL1P::val(2);
hwreg::write(divr);   // ein Store, nicht angegebene Felder = Resetwert
```

Beim Kompilieren abgewiesen werden: Werte außerhalb des Felds oder der erlaubten Werte, dasselbe Feld zweimal, Felder verschiedener Register in einem Zugriff, Schreiben von Read-only-Feldern, `modify()` auf Write-only-Registern oder auf Registern mit Flags, die durch Schreiben gelöscht werden, sowie rohe Zahlen statt Enum-Werten.

## Workflow

| Aufgabe | Befehl |
|---|---|
| Header neu erzeugen | `py Tools/HwReg/svd2hwreg.py Tools/HwReg/stm32h533.toml` |
| Prüfen, ob die Header aktuell sind | `py Tools/HwReg/svd2hwreg.py --check Tools/HwReg/stm32h533.toml` |
| Compile-Tests (ST-Toolchain) | `py Tools/HwReg/test/run_tests.py [--asm]` |

Die erzeugten Header werden eingecheckt, damit der CubeIDE-Build kein Python braucht. **Nie von Hand ändern.** Änderungen gehören in `stm32h533.toml`, danach wird neu erzeugt.

## Neue Peripherie oder Felder

1. In `stm32h533.toml` eine Tabelle `[SVD-Name]` anlegen. Ohne weitere Einträge entsteht ein Header mit rohen Zahlenwerten und 1-Bit-Feldern mit `Set`/`Clr`.
2. Für jedes Feld, das ihr benutzt, prüfen, ob die SVD vollständig ist. Häufig fehlen Werte oder sie sind falsch. Dann `enum`, `range`, `even` oder `bias` ergänzen, jeweils mit Quelle aus RM0481 oder DS14539.
3. Register mit rc_w0-/rc_w1-Flags (z. B. `TIMx_SR`) mit `clear_on_write = true` markieren. Die SVD kennt diese Eigenschaft nicht.
4. Neu erzeugen und die Tests laufen lassen.

STM32CubeIDE: Die Code-Analyse (Eclipse CDT) versteht `consteval` nicht. Selbst geschriebene consteval-Funktionen, deren Ergebnis in HwReg-Werte fließt, deshalb mit `HWREG_CONSTEVAL` deklarieren. Für den Compiler bleibt es `consteval`, die IDE sieht `constexpr`.

Bekannte SVD-Eigenheiten: Aufzählungsnamen sind nur `B_0x..`, deshalb kommen lesbare Namen immer aus dem Overlay. SPI1 heißt in der SVD `SPI`, USART1 heißt `USART` (Instanzname per `name = "spi1"` setzen). Felder-Arrays (z. B. GPIO `MODE0..15`) gibt es in der SVD nicht, sie sind einzelne Felder.
