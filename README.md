# Wave Generator
This project generates .wav files from a custom binary input format (`.mwv`).

### Important note
I will likely add features that may break backward compatibility. As a result, older `.mwv` files may produce incorrect output, and previous compilation or usage commands may no longer work in future versions.

## Compilation
Running the MakeFile builds the executable `wavgen`.
```bash
$ make
```

## Usage
The first argument specifies the mode in which the program runs. Currently, there are 3 modes: `logs`, `info` and `generate`. More modes may be added in the future.

### Example: `logs` mode
This command generates a `Logs.txt` file containing information about the loaded instrument sounds.
```bash
$ ./wavgen logs
```

### Example: `info` mode
This command prints information about the `.mwv` input file.
```bash
$ ./wavgen info INPUT.mwv

# ------------------------------------------------  Audio Generation Summary  ------------------------------------------------ #
|   Sample rate:                                    44100 Hz    |    Total samples:                                 14459331   |
|   Tempo:                                         30000 BPM    |    Beat duration:                                0.002 sec   |
|   Rendering notes:                                    5459    |    Total notes:                                       5925   |
|   Total pitch bends:                                   670    |    Total duration:                             327.876 sec   |
# ----------------------------------------------------  Other Statistics  ---------------------------------------------------- #
|   Duration:                                           5:27    |    Estimated size:                                 28.9 MB   |
# -----------------------------------------------------  End Of Summary  ----------------------------------------------------- #

```

### Example: `generate` mode
This mode takes two positional arguments:
- The input .mwv file
- The output .wav file to be generated

It also supports up to two optional flags:
- `-ui`: displays a simple UI
- `-pb`: displays a progress bar

Basic example:
```bash
$ ./wavgen generate INPUT.mwv OUTPUT.wav
```

Example with flags:
```bash
$ ./wavgen generate INPUT.mwv OUTPUT.wav -ui -pb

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

## Future Goals
Planned features, depending on implementation difficulty:
- Improved instrument samples, possibly with more detailed control.
- Additional drum instruments with more accurate sound modeling.
- Native MIDI support.
- *Maybe* even lyrics support.
- In the distant future, a full GUI with a sequencer for editing `.mwv` files.