# A Work-In-Progress MIDI Parser in C
The aim is to parse most `MIDI` files and convert them into the `.mwv` format used by the main project. Eventually, the conversion process should become fully internal, allowing a `MIDI` file to be provided directly and converted to `.wav` without intermediate steps.

### Current Status:
- The parser seems to be working on most `MIDI`s.
- The program ignores all `sysex` and most `meta` events.
- Error handling appears stable and memory management works.
- `conversion.set` is a text file used to used to configure the conversion process (e.g., mapping `MIDI` instruments to `.mwv` instruments, as well their relative volume). Do **NOT** delete it.
- Refactoring may be necessary in the future.

## Compilation
Running the MakeFile builds the executable `midiParser`.
```bash
$ make -f midiMake
```

## Usage
At the moment, the program converts the specified `MIDI` file to `.mwv` format, and can optionally adjust the playback speed at which the song is saved.
```bash
$ ./midiParser INPUT.mid OUTPUT.mwv RATE
```
`INPUT.mid` and `OUTPUT.mwv` are required arguments. `RATE` is a floating point value; if not specified, `1.0` will be used by default.

Example:
```bash
$ ./midiParser midis/Simple.mid export.mwv
```


## Sources
- [MIDI File Format Specification - Stanford CCRMA](https://ccrma.stanford.edu/~craig/14q/midifile/MidiFileFormat.html)
- [Standard MIDI File Specification](https://midimusic.github.io/tech/midispec.html)