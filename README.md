DOMjura (DOMjudge results application)
==================================================

DOMjura is a [DOMjudge](https://domjudge.org/) API parser that makes a nice results presentation.

DOMjura is easy to use: you just specify the DOMjudge URL and you are good to go.

## Requirements

DOMjura now requires the following software:

* Qt5 or higher
* DOMjudge 6.0 or higher
* The DejaVu Sans Mono font (bold and bold oblique)

## Compiling

Compiling can be done by installing Qt5, and then doing the following in the source directory (or by using Qt Creator):

```bash
qmake
make
./DOMjura
```

Note that the last line may be different on Mac OS X and Windows.

## Weighted scoring

DOMjura ranks teams by total score first and total penalty time second. Problem scores
are read from the DOMjudge problem data using the `points` or `score` field when
available. If no score is exposed, DOMjura automatically scores problem names ending
in `1`, `2`, or `3` as `2`, `5`, and `10` points respectively, so contests with
problems `A1` through `D3` work without extra configuration.

To override the automatic scores, set the `problemScores` Qt setting or the
`DOMJURA_PROBLEM_SCORES` environment variable with comma- or semicolon-separated
entries:

```bash
problemScores=A1=2,A2=5,A3=10
```

Problem IDs, short names, and names are all accepted as keys. Problems without an
explicit score default to `1`, which preserves the original solved-count behavior.

## Todo

In the future, DOMjura will support a mode in which one can use it during the contest as a live scorebaord. This is still in the works and is thus disabled in the UI.

## Screenshots

Note that these screenshots are now outdated, but the general idea still is the same

__The main window__

<img src="https://github.com/DOMjudge/DOMjura/raw/main/resources/Screenshots/Mainwindow.png" alt="Screenshot showing the startup window with basic configuration options">

__The settings dialog__

<img src="https://github.com/DOMjudge/DOMjura/raw/main/resources/Screenshots/Settings.png" alt="Screenshot showing a dialog with various settings">

__The results presentation__

<img width="800" src="https://github.com/DOMjudge/DOMjura/raw/main/resources/Screenshots/Results.png" alt="Screenshot showing the results of a contest">

## License

DOMjura is licensed under the [MIT License](LICENSE).

Copyright (c) 2004 - 2019 by the DOMjudge developers and all respective contributors.
