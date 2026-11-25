# FileExplorer+ — Project Plan

A step-by-step guide to building FileExplorer+, a fast Windows file explorer with
themes, file descriptions, and custom icons. Written for someone fairly new to C++:
each phase says **what** to build, **which Qt classes** to use, **which files** to
create, and **how to know it's done**.

> Tick the boxes (`- [x]`) as you go. Commit to git at the end of every phase.

---

## Contents

1. [Goals](#1-goals)
2. [Where the project is today](#2-where-the-project-is-today)
3. [Tools and libraries](#3-tools-and-libraries)
4. [How the code is organised](#4-how-the-code-is-organised)
5. [Qt concepts to learn first](#5-qt-concepts-to-learn-first)
6. [The phases](#6-the-phases)
7. [Testing strategy](#7-testing-strategy)
8. [Speed rules](#8-speed-rules)
9. [Common pitfalls on Windows](#9-common-pitfalls-on-windows)
10. [Git workflow](#10-git-workflow)
11. [Rough timeline](#11-rough-timeline)

---

## 1. Goals

**Must have (version 1.0)**
- Browse drives and folders quickly, even folders with thousands of files.
- Everyday file actions: open, rename, delete (to Recycle Bin), new folder, copy / cut / paste, drag and drop.
- **Custom icons** per file and per file type, falling back to the normal Windows icon.
- **Descriptions**: attach a note to any file or folder and see it in the file list.
- **Themes and theme packs**: change the look of the whole app; share themes as files.
- Remembers its window, last folder, and theme between runs.

**Nice to have (after 1.0)**
- Search, tabs, thumbnails/preview pane, favourites/pinned folders, undo for file actions.

---

## 2. Where the project is today

- [x] CMake project, C++20, warnings turned on
- [x] Git repository on branch `main`
- [x] Qt 6.10.3 + Qt's MinGW 13.1 (64-bit) installed in `C:\Qt`
- [x] Qt linked in `CMakeLists.txt` (Widgets, Sql, Concurrent, Svg); Qt DLLs copied after each build
- [x] Qt install checked with a test program (since removed; no `tests/` folder for now)
- [x] `src/main.cpp` opens an empty placeholder Qt window; `src/ui/window.h/.cpp` started
- [ ] CLion toolchain pointed at `C:\Qt\Tools\mingw1310_64`
- [ ] Qt setup committed to git

---

## 3. Tools and libraries

| Need | Use | Notes |
|---|---|---|
| Language | C++20 | |
| Build | CMake 3.22+ with presets | `cmake --preset mingw-debug` |
| Compiler | Qt's MinGW 13.1, 64-bit | Must match the Qt build |
| UI framework | Qt 6 Widgets | Native look, fast, great docs |
| Folder/file listing | `QFileSystemModel` | Loads in a background thread, caches, watches for changes |
| Views | `QTreeView`, `QListView` | Only draw visible rows, so huge folders stay fast |
| Windows icons | `QFileIconProvider` | Same icons as Windows Explorer |
| Database | SQLite via `QSqlDatabase` | Descriptions and icon overrides |
| Settings | `QSettings` | Window size, last folder, chosen theme |
| Background work | `QtConcurrent`, `QFutureWatcher` | Copying, searching |
| Themes | Qt stylesheets (`.qss`) + `QPalette` | CSS-like text files |
| Theme metadata | `QJsonDocument` | `theme.json` |
| Tests | Qt Test + CTest | `ctest --preset mingw-debug` |
| Shipping | `windeployqt` + Inno Setup | Installer for Windows |

**Keep the list short.** Everything above ships with Qt except Inno Setup. Only add a
new library when Qt really can't do the job (the one likely case is zip files for
theme packs — see Phase 7).

---

## 4. How the code is organised

### Layers

```
┌──────────────────────────────────────────────┐
│  UI  (src/ui)                                 │  windows, panels, dialogs, menus
│  Qt Widgets                                    │  → only talks to services
├──────────────────────────────────────────────┤
│  Services  (src/core)                         │  ThemeManager, DescriptionStore,
│  QtCore + QtSql, no widgets                    │  IconResolver, FileOperations, History
├──────────────────────────────────────────────┤
│  Storage                                      │  SQLite file, QSettings, theme folders
└──────────────────────────────────────────────┘
```

**Rule of thumb:** if a class draws something, it goes in `src/ui`. If it stores,
loads, decides, or calculates, it goes in `src/core`. Core classes can be tested
without opening a window.

### Folder layout (target)

```
FileExplorer+/
├─ CMakeLists.txt
├─ CMakePresets.json
├─ cmake/                      helper scripts (DeployQt.cmake)
├─ docs/
│  └─ PLAN.md                  this file
├─ src/
│  ├─ main.cpp                 creates QApplication + the main window, nothing else
│  ├─ version.h.in             version number template (filled in by CMake)
│  ├─ core/                    logic, no widgets (each class = .h + .cpp)
│  │  ├─ navigation_history.h/.cpp
│  │  ├─ database.h/.cpp
│  │  ├─ description_store.h/.cpp
│  │  ├─ icon_override_store.h/.cpp
│  │  ├─ theme.h/.cpp
│  │  ├─ theme_manager.h/.cpp
│  │  └─ file_operations.h/.cpp
│  └─ ui/
│     ├─ window.h/.cpp              the main window (already started)
│     ├─ address_bar.h/.cpp
│     ├─ icon_resolver.h/.cpp       custom icons (needs QtWidgets, so it lives here)
│     ├─ details_pane.h/.cpp        description editor, file info
│     ├─ file_list_view.h/.cpp      context menu, drag & drop
│     ├─ settings_dialog.h/.cpp     theme picker, icon rules
│     └─ copy_progress_dialog.h/.cpp
├─ resources/
│  ├─ resources.qrc           bundles files into the exe
│  ├─ app.ico
│  └─ app.rc                  sets the exe icon on Windows
├─ themes/
│  ├─ light/  theme.json  style.qss
│  └─ dark/   theme.json  style.qss  icons/
└─ tests/                    (optional — create when you add the first test)
   ├─ test_navigation_history.cpp
   ├─ test_description_store.cpp
   ├─ test_icon_resolver.cpp
   └─ test_theme_manager.cpp
```

### CMake targets (target)

| Target | Contains | Links |
|---|---|---|
| `core` | `src/core/*` | Qt6::Core, Qt6::Sql, Qt6::Concurrent |
| `ui` | `src/ui/*` | core, Qt6::Widgets, Qt6::Svg |
| `FileExplorerPlus` | `src/main.cpp` + resources | ui |
| `test_*` | one per test file | core (+ Qt6::Test) |

Today everything is compiled straight into `FileExplorerPlus`. Split out the `core`
and `ui` libraries when the first core class arrives (Phase 2), so tests can use it.

---

## 5. Qt concepts to learn first

Spend a few evenings on these before Phase 1. Every later phase depends on them.

| Concept | One-line idea | Where to read |
|---|---|---|
| **Signals and slots** | An object *emits* a signal ("I was clicked"); anything *connected* to it runs. | Qt docs: "Signals & Slots" |
| **Parent ownership** | Give a widget a parent and Qt deletes it for you. Rarely write `delete`. | Qt docs: "Object Trees & Ownership" |
| **Layouts** | `QHBoxLayout`, `QVBoxLayout`, `QSplitter` place widgets; never use fixed pixel positions. | Qt docs: "Layout Management" |
| **Model/View** | A *model* holds data (files), a *view* shows it (tree, list). One model, many views. | Qt docs: "Model/View Programming" ← most important |
| **`QString`** | Qt's text type. Use it for every path — it handles Unicode file names correctly. | Qt docs: "QString" |
| **The event loop** | `app.exec()` runs forever, handling clicks. Long work on this thread freezes the window. | Qt docs: "Threads and QObjects" |

Also run these Qt examples (Qt docs → Examples): **Dir View**, **Simple Tree Model**,
**Text Edit**, **Style Sheet**.

---

## 6. The phases

Each phase lists: **Goal → Files → Steps → Qt classes → Done when → Watch out for**.

---

### Phase 0 — Finish the setup

**Goal:** CLion builds and runs the Qt project with one click.

**Steps**
- [ ] CLion → Settings → Toolchains → add MinGW at `C:\Qt\Tools\mingw1310_64`, move to top
- [ ] CLion → CMake → Debug profile uses that toolchain
- [ ] Run `FileExplorerPlus` from CLion — the empty window opens
- [ ] Commit the Qt setup

**Done when:** the empty FileExplorer+ window opens from CLion.

---

### Phase 1 — Main window skeleton

**Goal:** An empty but real app window with menus, toolbar, and status bar.

**Files:** `src/ui/window.h/.cpp` (already started), update `src/main.cpp`, add `ui` target.

**Steps**
- [ ] Make the `window` class in `src/ui/window.h` derive from `QMainWindow` (add `Q_OBJECT`). Tip: Qt classes are usually named in PascalCase, e.g. `MainWindow`
- [ ] `main.cpp`: create `QApplication`, set app name/version, show your window instead of the placeholder `QMainWindow`, `return app.exec();`
- [ ] Menu bar: **File** (New Window, Exit), **Edit** (Copy, Cut, Paste, Rename, Delete), **View** (Details/Icons, Show hidden files), **Help** (About)
- [ ] Toolbar with Back, Forward, Up, Refresh (buttons do nothing yet)
- [ ] Central area: a `QSplitter` with two empty placeholder widgets
- [ ] Status bar showing "Ready"
- [ ] **About** dialog using `QMessageBox::about` showing `app::kVersion`
- [ ] Save/restore window size and splitter position with `QSettings` (`saveGeometry`/`restoreGeometry`, `saveState`/`restoreState`)

**Qt classes:** `QMainWindow`, `QMenuBar`, `QToolBar`, `QAction`, `QSplitter`, `QStatusBar`, `QSettings`, `QKeySequence`.

**Done when:** window opens, menus appear, size and position are remembered after restart.

**Watch out for:** every class with signals/slots needs `Q_OBJECT` in its header —
CMake's AUTOMOC (already on) handles the rest. Use `QAction` for menu items *and*
toolbar buttons so they share the same shortcut and enabled state.

---

### Phase 2 — Browsing and navigation

**Goal:** Move around the file system like Windows Explorer.

**Files:** `src/core/navigation_history.h`, `src/core/navigation_history.cpp`,
`src/ui/address_bar.h/.cpp`, `tests/test_navigation_history.cpp`.

**Steps**
- [ ] Folder tree (left): `QTreeView` + `QFileSystemModel`, filter to folders and drives, hide all columns except Name
- [ ] File list (right): second `QFileSystemModel` showing files and folders, `QTreeView` in "details" style
- [ ] Clicking a folder in the tree shows it on the right; double-clicking a folder on the right opens it
- [ ] Double-clicking a file opens it with `QDesktopServices::openUrl(QUrl::fromLocalFile(path))`
- [ ] **Address bar:** shows the current path; typing a path + Enter navigates; invalid path shows an error in the status bar
- [ ] Optional: `QCompleter` with a `QFileSystemModel` for path autocomplete in the address bar
- [ ] **`NavigationHistory`** class (core, no widgets): `visit(path)`, `back()`, `forward()`, `canGoBack()`, `canGoForward()`
- [ ] Wire Back / Forward / Up buttons and `Alt+Left`, `Alt+Right`, `Alt+Up`, `Backspace`
- [ ] Status bar: "N items" and, when files are selected, "M selected, total size"
- [ ] Start in the last folder used (from `QSettings`), or the home folder
- [ ] Unit tests for `NavigationHistory` (visit, back, forward, visiting after going back clears forward)

**Qt classes:** `QFileSystemModel`, `QTreeView`, `QHeaderView`, `QItemSelectionModel`, `QDesktopServices`, `QCompleter`, `QDir`, `QFileInfo`, `QStandardPaths`.

**Done when:** you can reach any folder on any drive using tree, address bar, double-click,
and Back/Forward/Up, and `C:\Windows\System32` opens without freezing.

**Watch out for:**
- Call `setRootPath()` on the model **and** `setRootIndex()` on the view.
- `QFileSystemModel` loads lazily: `rowCount()` is 0 until `directoryLoaded` fires.
- Disconnected network drives can be slow — never call blocking `QDir` functions on them from the UI thread.

---

### Phase 3 — File operations

**Goal:** Do everyday file management safely.

**Files:** `src/core/file_operations.h`, `src/core/file_operations.cpp`,
`src/ui/file_list_view.h/.cpp`, `src/ui/copy_progress_dialog.h/.cpp`.

**Steps**
- [ ] Right-click context menu on the file list: Open, Cut, Copy, Paste, Rename, Delete, New Folder, Properties
- [ ] **Rename** in place (F2): make the view editable with `fileModel->setReadOnly(false)`
- [ ] **New Folder** (Ctrl+Shift+N): creates "New folder", "New folder (2)", … and starts renaming it
- [ ] **Delete** (Del): confirm dialog, then `QFile::moveToTrash()` (Recycle Bin). Shift+Del = permanent delete with a stronger warning
- [ ] **Copy / Cut / Paste** (Ctrl+C / X / V): put file URLs on the clipboard with `QMimeData::setUrls()` so you can paste between FileExplorer+ and Windows Explorer
- [ ] **Background copy/move:** `FileOperations` runs on a worker thread via `QtConcurrent::run`, reports progress (files done, bytes done), and can be cancelled
- [ ] Progress dialog with a Cancel button, connected through `QFutureWatcher`
- [ ] **Name clash** dialog: Replace / Skip / Keep both
- [ ] **Drag and drop** within the app and to/from Windows Explorer (`setDragEnabled`, `setAcceptDrops`, `QDrag`)
- [ ] **Properties:** a simple dialog with name, type, size, dates, attributes
- [ ] Tests for `FileOperations` using `QTemporaryDir` (copy, move, clash handling, cancel)

**Qt classes:** `QMenu`, `QClipboard`, `QMimeData`, `QFile::moveToTrash`, `QtConcurrent`, `QFutureWatcher`, `QPromise`, `QProgressDialog`, `QMessageBox`, `QDrag`.

**Done when:** you can manage files for a day using only FileExplorer+, the window never
freezes during a large copy, and nothing is permanently deleted without a clear warning.

**Watch out for:**
- **Never touch widgets from a worker thread.** Send progress back with signals or `QFutureWatcher`.
- Test destructive operations only inside `QTemporaryDir` folders.
- Moving a file whose description is stored (Phase 6) should move the description too — leave a `// TODO` hook here.

---

### Phase 4 — Views and everyday comfort

**Goal:** Make browsing pleasant.

**Steps**
- [ ] **View modes:** Details (`QTreeView`) and Large icons (`QListView` with `setViewMode(QListView::IconMode)`), switched from the View menu; both share the same model
- [ ] Sorting by clicking column headers; folders always first
- [ ] **Show hidden files** toggle (`QDir::Hidden` in the model filter)
- [ ] Remember column widths, sort column, and view mode per user (`QSettings`)
- [ ] **Favourites / Quick access** list above the folder tree (Desktop, Documents, Downloads + user-pinned folders)
- [ ] Keyboard: type letters to jump to a file, Enter to open, F5 to refresh, Ctrl+L to focus the address bar
- [ ] Optional: **breadcrumb** address bar (clickable path segments), switching to a text box on click

**Qt classes:** `QListView`, `QStackedWidget`, `QStandardPaths`, `QListWidget`, `QShortcut`.

**Done when:** switching views keeps the selection and folder, and all settings survive a restart.

---

### Phase 5 — Custom icons *(README goal)*

**Goal:** Let users choose icons for specific files and file types, falling back to Windows icons.

**Files:** `src/core/database.h`, `src/core/icon_override_store.h`,
`src/ui/icon_resolver.h` (+ `.cpp` files), `tests/test_icon_resolver.cpp`.

**How an icon is chosen (first match wins)**

```
1. Override for this exact file/folder      (e.g. C:/Projects/todo.txt)
2. Override for this extension               (e.g. .txt)
3. Icon from the active theme's icons/ folder (Phase 7)
4. Windows default from QFileIconProvider
```

**Steps**
- [ ] **`Database`** class: opens `FileExplorerPlus.sqlite` in `QStandardPaths::AppDataLocation`, creates tables if missing, tracks a `schema_version` so later changes can upgrade old databases
- [ ] **`IconOverrideStore`**: get/set/remove overrides for a file path or an extension
- [ ] **`IconResolver`**: subclass `QFileIconProvider`, override `icon(const QFileInfo&)` to check steps 1–3, and call the base class for step 4; install with `model->setIconProvider(...)`. (Because it needs `QFileIconProvider` from QtWidgets, this class lives in `ui`, while the rules it reads come from `IconOverrideStore` in core.)
- [ ] **Cache** loaded `QIcon`s by icon-file path (`QHash<QString, QIcon>`) so each image is read from disk once
- [ ] Copy chosen icon files into `AppData/FileExplorer+/icons/` so they keep working if the original is moved
- [ ] Context menu: **Change icon…** (this file) and **Change icon for all .xyz files…**, plus **Reset icon**
- [ ] Settings dialog page listing all extension rules with add/remove
- [ ] Support `.ico`, `.png`, and `.svg` icons
- [ ] Tests: resolver order, extension matching is case-insensitive, missing icon file falls back cleanly

**Database tables**

```sql
CREATE TABLE schema_version (version INTEGER NOT NULL);

CREATE TABLE icon_overrides (
    kind      TEXT NOT NULL CHECK (kind IN ('file', 'extension')),
    key       TEXT NOT NULL COLLATE NOCASE,   -- full path or ".txt"
    icon_path TEXT NOT NULL,
    PRIMARY KEY (kind, key)
);
```

**Done when:** a custom icon set for `.txt` shows on every text file, a per-file icon beats
it, and removing both brings back the Windows icon.

**Watch out for:** Windows paths are case-insensitive — always compare with `COLLATE NOCASE`
in SQL and `Qt::CaseInsensitive` in C++. Store paths with forward slashes
(`QDir::fromNativeSeparators`) so the same file always has the same key.

---

### Phase 6 — File descriptions *(README goal)*

**Goal:** Attach a note to any file or folder, see it in the list, and edit it easily.

**Files:** `src/core/description_store.h`, `src/core/description_store.cpp`,
`src/ui/details_pane.h/.cpp`, `tests/test_description_store.cpp`.

**Steps**
- [ ] **`DescriptionStore`**: `get(path)`, `set(path, text)`, `remove(path)`, `move(oldPath, newPath)` (also moves descriptions of everything inside a moved folder)
- [ ] Cache descriptions for the current folder in memory when it opens (one SQL query per folder, not one per file)
- [ ] **Details pane** on the right side: file name, size, dates, and a multi-line description editor that saves automatically (after a short pause or when focus leaves)
- [ ] **Description column** in the Details view: wrap the file model in a proxy model that adds one extra column (subclass `QIdentityProxyModel`, override `columnCount`, `data`, `headerData`)
- [ ] Show a small marker or tooltip on files that have a description
- [ ] Hook into Phase 3: rename/move/delete inside FileExplorer+ updates or removes descriptions
- [ ] Optional: **Find files with descriptions** containing some text
- [ ] Tests: set/get, move a folder moves child descriptions, case-insensitive paths

**Database table**

```sql
CREATE TABLE descriptions (
    path       TEXT PRIMARY KEY COLLATE NOCASE,
    text       TEXT NOT NULL,
    updated_at INTEGER NOT NULL            -- seconds since 1970
);
```

**Done when:** you can write a description, close the app, reopen it, and see the
description in both the column and the details pane.

**Watch out for:** files renamed or moved **outside** FileExplorer+ lose their description
(the path no longer matches). That's acceptable for 1.0. A later fix: also store the
Windows file ID (from `GetFileInformationByHandle`) and use it to re-find moved files.

---

### Phase 7 — Themes and theme packs *(README goal)*

**Goal:** Change the whole look of the app, live, and share themes as files.

**Files:** `src/core/theme.h`, `src/core/theme_manager.h` (+ `.cpp`),
`themes/light/`, `themes/dark/`, `tests/test_theme_manager.cpp`.

**What a theme is** — a folder:

```
themes/midnight/
├─ theme.json      name, author, version, colours
├─ style.qss       stylesheet rules (like CSS)
└─ icons/          optional: folder.svg, file.svg, txt.svg, … (used by IconResolver step 3)
```

**`theme.json` example**

```json
{
  "name": "Midnight",
  "author": "Your Name",
  "version": "1.0.0",
  "base": "dark",
  "colors": {
    "window": "#1e1e1e",
    "text": "#dddddd",
    "accent": "#3a7bd5"
  }
}
```

**Steps**
- [ ] **`Theme`** struct: loads and validates `theme.json`; reports clear errors for bad files
- [ ] **`ThemeManager`**: finds themes in the app's `themes/` folder **and** the user folder (`AppData/FileExplorer+/themes`), applies one, remembers the choice in `QSettings`
- [ ] Apply a theme = set a `QPalette` from `colors` + `qApp->setStyleSheet(style.qss)`; use the **Fusion** style (`QApplication::setStyle("Fusion")`) so colours apply consistently
- [ ] Allow `@accent`-style colour variables in `style.qss`, replaced with values from `theme.json` before applying (so a theme can change one colour in one place)
- [ ] Built-in **Light** and **Dark** themes; optionally follow Windows light/dark mode (`QStyleHints::colorScheme()`)
- [ ] Settings dialog: theme list with a preview, **Apply**, **Open themes folder**
- [ ] **Theme packs:** first version = "Install theme…" picks a folder and copies it into the user themes folder
- [ ] Later: single-file packs (`.fextheme` = zip of the folder). Qt has no public zip API, so add a small library such as **miniz** (via vcpkg or CMake FetchContent) at that point
- [ ] Hot reload (developer helper): watch the active theme folder with `QFileSystemWatcher` and re-apply on save — makes designing themes much faster
- [ ] Tests: valid theme loads, missing/invalid `theme.json` reports an error, colour variables are substituted

**Done when:** switching themes changes the whole UI instantly, the choice survives a restart,
and a theme folder copied from another PC works.

**Watch out for:** stylesheets are powerful but can be slow if very large or if they use
lots of complex selectors on item views — keep item-view rules simple.

---

### Phase 8 — Search

**Goal:** Find files by name in the current folder and below.

**Steps**
- [ ] Search box in the toolbar (Ctrl+F); results replace the file list until cleared
- [ ] Walk folders with `QDirIterator` on a worker thread; send results back in batches (e.g. every 200 files) so the list fills smoothly
- [ ] Cancel the previous search when the text changes; show "Searching… N found"
- [ ] Wildcards (`*.txt`) and plain "contains" matching, case-insensitive
- [ ] Optional: also search descriptions (SQLite `LIKE`)

**Qt classes:** `QDirIterator`, `QtConcurrent`, `QStandardItemModel`, `QRegularExpression::wildcardToRegularExpression`.

**Done when:** searching your whole user folder never freezes the window and can be cancelled.

---

### Phase 9 — Performance pass

**Goal:** Prove it's fast and fix anything that isn't.

**Steps**
- [ ] Always measure with the **Release** build (`mingw-release` preset)
- [ ] Time key actions with `QElapsedTimer` and log them in Debug builds
- [ ] Targets: app start < 0.5 s; first rows of a 10,000-file folder < 0.2 s; scrolling smooth; switching themes < 0.2 s
- [ ] Test folders: `C:\Windows\System32`, `C:\Windows\WinSxS`, a folder with 50,000 generated empty files (make a small script)
- [ ] Check icons are cached and descriptions are loaded per folder, not per row
- [ ] Turn off things you don't use: `fileModel->setResolveSymlinks(false)` and, if needed, `QFileSystemModel::DontWatchForChanges` for very large folders

**Done when:** all targets are met on your PC in Release.

---

### Phase 10 — Packaging and release

**Goal:** Anyone can download and install FileExplorer+.

**Steps**
- [ ] App icon: `resources/app.ico` + `resources/app.rc`, added to the executable in CMake
- [ ] Release build is a GUI app (no console) — already set by `WIN32_EXECUTABLE` in CMake
- [ ] Bump `VERSION` in `CMakeLists.txt` (the app reads it automatically)
- [ ] `windeployqt --release` into a clean `dist/` folder; add the `themes/` folder
- [ ] Test on a PC or virtual machine **without** Qt installed
- [ ] Installer with **Inno Setup**: Start-menu shortcut, uninstaller, optional "Open with FileExplorer+" folder context menu
- [ ] `LICENSE` file for your project and a note that the app uses Qt under the LGPL (ship Qt as DLLs — `windeployqt` does this)
- [ ] Publish on GitHub Releases with a short changelog
- [ ] Later: code signing (avoids the Windows SmartScreen warning) and automatic builds with GitHub Actions

**Done when:** a fresh Windows PC can install, run, and uninstall the app.

---

## 7. Testing strategy

- **Tests are optional but worth it for core classes.** When you add the first one, create `tests/` again with a `CMakeLists.txt`, add `enable_testing()` + `add_subdirectory(tests)` to the root `CMakeLists.txt`, and write one Qt Test file per class.
- **File tests always run inside `QTemporaryDir`** — never on real folders.
- **Databases in tests use `:memory:`** SQLite so each test starts clean.
- **UI gets a manual checklist** at the end of each phase (the "Done when" lines above).
- Run `ctest --preset mingw-debug` before every commit.

---

## 8. Speed rules

1. **Never block the UI thread.** Anything that touches many files or the network runs in the background.
2. **Let the model/view do the work.** Views only draw what's on screen; don't create a widget per file.
3. **Cache what's expensive:** icons, descriptions for the current folder, parsed themes.
4. **Batch database work:** one query per folder, wrap many writes in a transaction.
5. **Measure in Release**, not Debug.

---

## 9. Common pitfalls on Windows

| Pitfall | What to do |
|---|---|
| Paths are case-insensitive | Compare with `Qt::CaseInsensitive`; SQL `COLLATE NOCASE` |
| Backslashes vs slashes | Store with `/` (`QDir::fromNativeSeparators`), show with `\` (`toNativeSeparators`) |
| Unicode file names | Always use `QString` for paths, never `std::string` |
| Paths longer than 260 characters | Add a `longPathAware` application manifest in Phase 10 |
| "Access denied" folders (e.g. `C:\System Volume Information`) | Show a friendly message, don't crash |
| Slow / disconnected network drives | Never query them on the UI thread |
| Deleting is dangerous | Recycle Bin by default, always confirm, test in temp folders |

---

## 10. Git workflow

- One **branch per phase**: `phase-1-main-window`, `phase-2-navigation`, …
- **Commit small and often** — every time something works.
- Merge into `main` when the phase's "Done when" is met and tests pass.
- Tag releases: `v0.1.0`, `v0.2.0`, … `v1.0.0`.

---

## 11. Rough timeline

For someone learning C++ and Qt part-time (a few hours a week). Faster is fine; slower is normal.

| Phase | Estimate |
|---|---|
| 0 Setup + 5 Qt concepts | 1 week |
| 1 Main window | 1 week |
| 2 Navigation | 2 weeks |
| 3 File operations | 3 weeks |
| 4 Views & comfort | 1–2 weeks |
| 5 Custom icons | 2 weeks |
| 6 Descriptions | 2 weeks |
| 7 Themes & packs | 2–3 weeks |
| 8 Search | 1 week |
| 9 Performance | 1 week |
| 10 Release | 1 week |
| **Total to 1.0** | **about 4–5 months** |

A good first public release (`v0.5`) is after Phase 4: a fast, usable explorer without
the special features yet.
