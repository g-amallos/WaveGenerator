# Wave Generator
This project generates `.wav` files from a custom binary input format (`.mwv`). It can also convert `MIDI` files to that format, as well as generate the `.wav` directly from a given `MIDI` file.

### Important note
I will likely add features that may break backward compatibility. As a result, older `.mwv` files may produce incorrect output, and previous compilation or usage commands may no longer work in future versions.

## Compilation
Running the MakeFile builds the executable `wavgen`.
```bash
$ make
```

## Usage
The first argument specifies the mode in which the program runs. Currently, there are 5 modes:

`logs`, `info`, `generate`, `convert` and `render`. More modes may be added in the future.

### `logs` Mode
This command generates a `Logs.txt` file containing information about the loaded instrument sounds.
```bash
$ ./wavgen logs
```

### `info` Mode
Prints information about the given `.mwv` input file.
```bash
$ ./wavgen info INPUT.mwv
```
Example:
```bash
$ ./wavgen info MWVs/BohemianRhapsody.mwv

# ------------------------------------------------  Audio Generation Summary  ------------------------------------------------ #
|   Sample rate:                                    44100 Hz    |    Total samples:                                 14459243   |
|   Tempo:                                         30000 BPM    |    Beat duration:                                0.002 sec   |
|   Rendering notes:                                    5459    |    Total notes:                                       5925   |
|   Total pitch bends:                                   672    |    Total duration:                             327.874 sec   |
# ----------------------------------------------------  Other Statistics  ---------------------------------------------------- #
|   Duration:                                           5:27    |    Estimated size:                                 28.9 MB   |
# -----------------------------------------------------  End Of Summary  ----------------------------------------------------- #

```

### `generate` Mode
Required arguments:
- Input `.mwv` file.
- Output `.wav` file.

Optional flags:
- `-ui`: Displays a statistics screen.
- `-pb`: Displays a progress bar.

Basic example:
```bash
$ ./wavgen generate INPUT.mwv OUTPUT.wav
```

Example with flags:
```bash
$ ./wavgen generate MWVs/BohemianRhapsody.mwv test.wav -ui -pb

# ------------------------------------------------  Audio Generation Summary  ------------------------------------------------ #
|   Sample rate:                                    44100 Hz    |    Total samples:                                 14459331   |
|   Tempo:                                         30000 BPM    |    Beat duration:                                0.002 sec   |
|   Rendering notes:                                    5459    |    Total notes:                                       5925   |
|   Total pitch bends:                                   670    |    Total duration:                             327.876 sec   |
# ----------------------------------------------------  Other Statistics  ---------------------------------------------------- #
|   Duration:                                           5:27    |    Estimated size:                                 28.9 MB   |
# -----------------------------------------------------  End Of Summary  ----------------------------------------------------- #


Generating audio...

[=====================================================================================================]    100.00%     5925/5925

Generation is complete
```

### `convert` Mode
Required arguments:
- Input `.mid` file.
- Output `.mwv` file.

Optional flags:
- `-ui`: Displays a statistics screen on success.
- `-rate FLOAT`: Adjusts the playback speed (default value is `1.0`).
- `-settings FILE`: Loads a custom `.set` configuration file.

The `.set` format specifies how `MIDI` instruments map to `MWV` instruments, as well as their relative volume levels.
See the required `conversion.set` file for an example. Do **not** delete it.

Basic example:
```bash
$ ./wavgen convert INPUT.mid OUTPUT.mwv
```
Advanced example:
```bash
$ ./wavgen convert INPUT.mid OUTPUT.mwv -ui -rate FP_RATE -settings SETTINGS.set
```

Example output:
```bash
$ ./wavgen convert MIDIs/BohemianRhapsody.mid export.mwv -ui

# ---------------------------------------------  MIDI-to-MWV Conversion Summary  --------------------------------------------- #
# - MIDI Instruments  - - - - - - - - - - - - - - - -  Notes  - - -  MWV Instruments  - - - - - - - - - - - - - - -  Volumes - #
|   [Choir Aahs]                                         262   -->   [Voice 3 (Aah)]                                  (0.42)   |
|   [Acoustic Grand Piano]                              1920   -->   [Acoustic Grand Piano]                           (0.50)   |
|   [String Ensemble 1]                                  779   -->   [Strings 1]                                      (0.22)   |
|   [French Horn]                                        142   -->   [French Horn]                                    (0.30)   |
|   [Drums]                                             1114   -->   [Drums]                                           (N/A)   |
|   [Electric Bass (Finger)]                             480   -->   [Slap Bass]                                      (0.70)   |
|   [Alto Sax]                                           138   -->   [Trumpet 2]                                      (0.30)   |
|   [Distortion Guitar]                                  546   -->   [Overdriven Guitar]                              (0.35)   |
|   [English Horn]                                       137   -->   [French Horn]                                    (0.40)   |
|   [Synth Brass 1]                                      154   -->   [Trombone Hard]                                  (0.28)   |
|   [Timpani]                                            178   -->   [None (Ignored)]                                 (0.20)   |
|   [Orchestra Hit]                                       75   -->   [None (Ignored)]                                 (0.30)   |
# -----------------------------------------------------  End Of Summary  ----------------------------------------------------- #

```


## `render` Mode
Required arguments:
- Input `.mid` file.
- Output `.wav` file.

Optional flags:
- `-ui`: Displays a statistics screen on success.
- `-pb`: Displays a progress bar.
- `-rate FLOAT`: Adjusts the playback speed (default value is `1.0`).
- `-settings FILE`: Loads a custom `.set` configuration file.

Basic example:
```bash
$ ./wavgen render INPUT.mid OUTPUT.wav
```
Advanced example:
```bash
$ ./wavgen render INPUT.mid OUTPUT.wav -ui -pb -rate FP_RATE -settings SETTINGS.set
```
Example output:
```bash
$ ./wavgen render MIDIs/BohemianRhapsody.mid test.wav -ui -pb

# ---------------------------------------------  MIDI-to-MWV Conversion Summary  --------------------------------------------- #
# - MIDI Instruments  - - - - - - - - - - - - - - - -  Notes  - - -  MWV Instruments  - - - - - - - - - - - - - - -  Volumes - #
|   [Choir Aahs]                                         262   -->   [Voice 3 (Aah)]                                  (0.42)   |
|   [Acoustic Grand Piano]                              1920   -->   [Acoustic Grand Piano]                           (0.50)   |
|   [String Ensemble 1]                                  779   -->   [Strings 1]                                      (0.22)   |
|   [French Horn]                                        142   -->   [French Horn]                                    (0.30)   |
|   [Drums]                                             1114   -->   [Drums]                                           (N/A)   |
|   [Electric Bass (Finger)]                             480   -->   [Slap Bass]                                      (0.70)   |
|   [Alto Sax]                                           138   -->   [Trumpet 2]                                      (0.30)   |
|   [Distortion Guitar]                                  546   -->   [Overdriven Guitar]                              (0.35)   |
|   [English Horn]                                       137   -->   [French Horn]                                    (0.40)   |
|   [Synth Brass 1]                                      154   -->   [Trombone Hard]                                  (0.28)   |
|   [Timpani]                                            178   -->   [None (Ignored)]                                 (0.20)   |
|   [Orchestra Hit]                                       75   -->   [None (Ignored)]                                 (0.30)   |
# ------------------------------------------------  Audio Generation Summary  ------------------------------------------------ #
|   Sample rate:                                    44100 Hz    |    Total samples:                                 14459243   |
|   Tempo:                                         30000 BPM    |    Beat duration:                                0.002 sec   |
|   Rendering notes:                                    5459    |    Total notes:                                       5925   |
|   Total pitch bends:                                   672    |    Total duration:                             327.874 sec   |
# ----------------------------------------------------  Other Statistics  ---------------------------------------------------- #
|   Duration:                                           5:27    |    Estimated size:                                 28.9 MB   |
# -----------------------------------------------------  End Of Summary  ----------------------------------------------------- #


Generating audio...

[=====================================================================================================]    100.00%     5925/5925

Generation is complete
```


## Future Goals
Planned features, depending on implementation difficulty:
- Detailed documentation of the `.set` and `.mwv` file format.
- Improved instrument samples, possibly with more detailed control.
- Additional drum instruments with more accurate sound modeling.
- *Maybe* even lyrics support.
- In the distant future, a full GUI with a sequencer for editing `.mwv` files.