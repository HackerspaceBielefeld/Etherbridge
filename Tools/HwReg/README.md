# HwReg – typisierter Registerzugriff aus dem SVD

`svd2hwreg.py` erzeugt aus der SVD von ST (`svd/STM32H533.svd`, Apache-2.0) pro Peripherie einen C++20-Header unter `Libs/HwReg/stm32h533/`. Die Basis-Templates liegen in `Libs/HwReg/HwReg.hpp`.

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
3. Register mit Flags, die durch Schreiben gelöscht werden, markieren: `clear_on_write = "w0"` für rc_w0 (z. B. `TIMx_SR`), `"w1"` für rc_w1. Die SVD kennt diese Eigenschaft nicht. `modify()` wird darauf abgewiesen, und `write()` schreibt in nicht angegebene Flags den Wert ohne Wirkung. `write(tim2::SR::UIF::Clr)` löscht also nur UIF.
4. Neu erzeugen und die Tests laufen lassen.

**Indizierte Felder:** Mit `index_fields = true` (Register-Eintrag im Overlay) werden gleich aufgebaute Felder wie `MODE0..MODE15` zu einem Feld `MODE`. Es gibt zwei Zugriffsarten:
- `MODE::at<5>::Output`: Index zur Compile-Zeit, ein normales Feld mit Konstanten.
- `MODE::val(pin, E::Output)`: Index aus einer Schleife oder Variable. Ergibt einen `hwreg::DynVal`, dessen Maske ein Wert ist. In einer `static constexpr`-Variable wird auch das beim Kompilieren berechnet, ein Fehler (Index, Wert, doppeltes Feld) ist dann ein Build-Fehler. Zur Laufzeit führt er zu einem Trap. Indizes sind die echten Nummern (`AFRH::AFSEL::val(9, …)`). Ein Beispiel ist `BoardPins::initPort()`.

**Falsche Resetwerte der SVD** korrigiert `reset` im Register-Eintrag, entweder für alle Instanzen oder je Instanz (`{ GPIOA = 0x.., default = 0x.. }`). Werte, die sich je Instanz unterscheiden, werden zu Template-Parametern. Das ist wichtig, weil `write()` nicht angegebene Felder mit dem Resetwert füllt. Die GPIO-Resetwerte der ST-SVD (MODER, OSPEEDR, PUPDR, SECCFGR) sind die von Port I und deshalb für A–H falsch.

**Wiederholte Kanalblöcke** wie bei der GPDMA (`GPDMA_C0CR` … `GPDMA_C7CR`, Abstand 0x80) beschreibt die Tabelle `[X.channels]`: `pattern` (regulärer Ausdruck mit zwei Gruppen: Kanalnummer und Registername), `stride`, `alias` und `types` (Kanalbereiche je Layout). Pro Typ entsteht eine Vorlage mit der Kanal-Basisadresse als Parameter (`GpdmaChannel_`, `GpdmaChannel2D_`), in der Peripherie die Aliase `C0` … `C7` und `ch<N>` für einen Index als Template-Argument. Der Generator prüft, dass alle Kanäle eines Typs dasselbe Layout haben. Overlay-Einträge für Kanalregister stehen ohne Präfix (`"CR.PRIO"`). Enums von Registern, die in mehreren Kanaltypen vorkommen, entstehen nur einmal; alle Kanäle teilen sich denselben Enum-Typ.

**Zugriffsbreite:** `write()`/`read()` greifen immer mit 32 Bit zu. Wo die Breite eine Bedeutung hat, z. B. bei `SPI_TXDR`/`SPI_RXDR` (ein 32-Bit-Zugriff schiebt bis zu vier 8-Bit-Frames), gibt es `Reg::refAs<uint8_t>()`.

**Kern-Peripherien** stehen nicht in der SVD von ST. Sie werden in eigenen, von Hand geschriebenen SVDs beschrieben (Quelle: PM0264) und unter `[device] extra_svds` eingetragen: `svd/armv8m_mpu.svd` (MPU) und `svd/armv8m_core.svd` (SysTick, NVIC, Teil des SCB: AIRCR, SHPR1–3). Danach funktionieren sie wie jede andere Peripherie (z. B. `[MPU]` im Overlay, `hw::mpu`). Der Generator kann keine Register-Arrays (`dim`); die NVIC-Register stehen deshalb einzeln in der SVD (ISER0–4 usw., IPR0–33 für die Interrupts 0–132 des STM32H533). Namen dürfen nicht doppelt vorkommen. Werte, die nach dem Reset UNKNOWN sind, stehen dort als 0.

**Doppelte Registersichten** blendet `skip = true` im Register-Eintrag aus. Die ST-SVD beschreibt bei den USARTs CR1, CR3 und ISR zweimal: im FIFO-Modus (`RXFNE`, `TXFNF`, …) und als `*_ALTERNATE1` mit den Namen ohne FIFO (`RXNE`, `TXE`, …) für dieselben Bits. Erzeugt wird nur die FIFO-Sicht (`"*_ALTERNATE1" = { skip = true }`). Feld-Einträge, die nur übersprungene Register treffen, lehnt der Generator ab.

Hinweis für Treiber: `constexpr`-Registerwerte in Funktionen als `static constexpr` anlegen. Normale lokale `constexpr`-Objekte kopiert GCC bei `-Og` auf den Stack und rechnet teilweise zur Laufzeit.

Peripherien mit gleichem Registerlayout (z. B. TIM2/TIM5, GPIOA–H) bekommen **eine** Vorlage mit einem Alias pro Instanz: `instances = ["TIM2", "TIM5"]` ergibt `tim2_tim5.hpp` mit `hw::tim2` und `hw::tim5`. Der Generator prüft, dass das Layout wirklich identisch ist, und lehnt sonst ab (z. B. TIM3, ein 16-Bit-Timer). Was außerhalb der Peripherie liegt, etwa die RCC-Enable-Bits oder IRQ-Nummern, unterscheidet sich je Instanz und gehört als kleine Zuordnungstabelle in den Treiber (siehe `TimRcc` in `Src/Board.cpp`). Header, die das Overlay nicht mehr erzeugt, meldet der Generator als `ORPHAN`; `--check` schlägt dann fehl.

STM32CubeIDE: Die Code-Analyse (Eclipse CDT) versteht `consteval` nicht. Selbst geschriebene consteval-Funktionen, deren Ergebnis in HwReg-Werte fließt, deshalb mit `HWREG_CONSTEVAL` deklarieren. Für den Compiler bleibt es `consteval`, die IDE sieht `constexpr`.

Bekannte SVD-Eigenheiten: Aufzählungsnamen sind nur `B_0x..`, deshalb kommen lesbare Namen immer aus dem Overlay. SPI1 heißt in der SVD `SPI`, USART1 heißt `USART` (Instanzname per `name = "spi1"` bzw. `names = { USART = "usart1" }` setzen). Felder-Arrays (z. B. GPIO `MODE0..15`) gibt es in der SVD nicht, sie sind einzelne Felder. Heißt ein Feld wie sein Register (z. B. `TIM2_PSC.PSC`), wird es in `VALUE` umbenannt (`tim2::PSC::VALUE`), weil C++ eine verschachtelte Klasse mit dem Namen der umgebenden Klasse verbietet. Im Overlay bleibt der SVD-Name (`"PSC.PSC"`).
