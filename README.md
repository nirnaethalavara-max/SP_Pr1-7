# SP_Pr1-7 — Графіка GDI, растравыя выявы (Bitmap) і шрыфты ў Win32 API

*[Беларуская](#беларуская) | [English](#english)*

---

## Беларуская

Навучальны дэсктопны праект на мове **C++** з выкарыстаннем **Win32 API** і **Windows GDI** (Visual Studio), прысвечаны адмалёўцы геаметрычных фігур з рознымі тыпамі заліўкі, вываду растравых выяў (Bitmap) і працы са стандартным дыялогам выбару шрыфту.

### Апісанне функцыяналу

* **Вектарная графіка і карыстальніцкія шчоткі (`MyDraw` / `MyDrawScene`)**
  Пабудова складнай геаметрычнай кампазіцыі (цэнтральны прамавугольнік з двума бакавымі сегментамі-«вушкамі») з выкарыстаннем розных інструментаў GDI:
  * **Шахматны ўзор (`CreatePatternBrush`):** стварэнне ўласнай шчоткі на аснове манахромнага бітмапа `8×8` (`CreateBitmap` з бітавымі маскамі `0xAA` і `0x55`) для заліўкі цэнтральнага прамавугольніка (`Rectangle`).
  * **Штрыхавыя заліўкі (`CreateHatchBrush`):** выкарыстанне прамой (`HS_CROSS`) і дыяганальнай (`HS_DIAGCROSS`) штрыхоўкі на каляровым фоне (`RGB(6, 204, 113)`) для малявання хорд (`Chord`).
  * **Кіраванне рэсурсамі GDI:** карэктнае захаванне старых аб'ектаў кантэксту (`SelectObject`) і вызваленне памяці (`DeleteObject`).

* **Вывад растравых выяў (`DrawBMP`)**
  Загрузка бітмапа з рэсурсаў прыкладання (`LoadImage` / `IDB_BITMAP1`), стварэнне сумяшчальнага кантэксту ў памяці (`CreateCompatibleDC`) і папіксельнае капіраванне выявы ў акно (`BitBlt`).

* **Выбар і стварэнне шрыфту (`MyFontCreate`)**
  Выклік стандартнага сістэмнага дыялога налады шрыфту (`ChooseFont`) і стварэнне лагічнага шрыфту (`CreateFontIndirect`) на аснове выбару карыстальніка.

### Тэхналогіі і патрабаванні
* **Мова:** C++
* **API:** Windows API (Win32, GDI, Common Dialogs)
* **Асяроддзе распрацоўкі:** Microsoft Visual Studio (з выкарыстаннем `pch.h`)
* **Платформы зборкі:** `x64`, `Win32` (`Debug` / `Release`)

### Зборка і запуск
1. Клануйце рэпазіторый або спампуйце архіў з кодам.
2. Адкрыйце файл рашэння (`.sln`) або праекта (`.vcxproj`) у **Visual Studio**.
3. Абярыце патрэбную канфігурацыю (`Debug` / `Release`) і разраднасць (`x64` / `Win32`).
4. Націсніце `Ctrl + F5` для зборкі і запуску прыкладання.

---

## English

An educational **C++** desktop project built with the **Win32 API** and **Windows GDI** in Visual Studio, demonstrating geometric drawing with custom brushes, bitmap rendering, and standard font selection dialogs.

### Features Overview

* **Vector Graphics & Custom Brushes (`MyDraw` / `MyDrawScene`)**
  Renders a composite geometric shape (a central rectangle flanked by two side arc segments) using various GDI tools:
  * **Checkerboard Pattern (`CreatePatternBrush`):** creates a custom brush from an `8×8` monochrome bitmap (`CreateBitmap` with bitmasks `0xAA` and `0x55`) to fill the central `Rectangle`.
  * **Hatch Fills (`CreateHatchBrush`):** applies cross (`HS_CROSS`) and diagonal cross (`HS_DIAGCROSS`) hatch patterns over a colored background (`RGB(6, 204, 113)`) to draw side `Chord` segments.
  * **GDI Resource Management:** properly restores previous device context objects (`SelectObject`) and frees allocated handles (`DeleteObject`).

* **Bitmap Rendering (`DrawBMP`)**
  Loads a bitmap resource (`LoadImage` / `IDB_BITMAP1`), creates a compatible memory device context (`CreateCompatibleDC`), and performs a 1:1 pixel transfer to the window (`BitBlt`).

* **Font Selection (`MyFontCreate`)**
  Opens the standard Windows font dialog (`ChooseFont`) and creates a logical font handle (`CreateFontIndirect`) based on user preferences.

### Tech Stack & Requirements
* **Language:** C++
* **API:** Windows API (Win32, GDI, Common Dialogs)
* **IDE:** Microsoft Visual Studio (Precompiled Headers `pch.h`)
* **Build Platforms:** `x64`, `Win32` (`Debug` / `Release`)

### Build & Run
1. Clone the repository or download the source archive.
2. Open the `.sln` solution file or `.vcxproj` project file in **Visual Studio**.
3. Select the desired configuration (`Debug` / `Release`) and platform (`x64` / `Win32`).
4. Press `Ctrl + F5` to build and run the application.
