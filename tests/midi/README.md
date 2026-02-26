# A Work-In-Progress MIDI parser in C
The aim is to parse most `MIDI` files and convert them into the `.mwv` format used by the main project. Eventually, the conversion process should become fully internal, allowing a `MIDI` file to be provided directly and converted to `.wav` without intermediate steps.

### Current Status:
- The parser is incomplete and fails on many valid MIDI files.
- The program can detect some Meta/MIDI messages.
- Error handling is fragile and not yet robust.
- Memory management is minimal; the OS currently handles cleanup.
- Refactoring is expected in the near future.

## Compilation
Running the MakeFile builds the executable `midiParser`.
```bash
$ make -f midiMake
```

## Usage
At the moment, the program only attempts to parse and print information from a given `MIDI` file:
```bash
$ ./midiParser midis/Simple.mid
Parsed Header:
- Length (4B):   6
- Format (2B):   0
- Tracks (2B):   1
- Division (2B): 384
Parsing Track (Bytes: 65)
Meta Event: [Time signature]
Meta Event: [Tempo setting]
Meta Event: [Sequence or track name]
MIDI Event: [Program Change]: channel=0, program=5
MIDI Event: [Note ON]: channel=0, key=60, velocity=50
MIDI Event: [Note ON]: channel=0, key=64, velocity=50
MIDI Event: [Note ON]: channel=0, key=67, velocity=50
MIDI Event: [Note OFF]: channel=0, key=67, velocity=0
MIDI Event: [Note OFF]: channel=0, key=64, velocity=0
MIDI Event: [Note OFF]: channel=0, key=60, velocity=0
Meta Event: [End of track]
End of Track (events=11)
Parsed the whole MIDI file
```

And here's an example where it fails:
```bash
$ ./midiParser midis/SomeMidiFile.mid
Parsed Header:
- Length (4B):   6
- Format (2B):   1
- Tracks (2B):   2
- Division (2B): 240
Parsing Track (Bytes: 19)
Meta Event: [Time signature]
Meta Event: [Tempo setting]
Meta Event: [End of track]
End of Track (events=3)
Parsing Track (Bytes: 30097)
Meta Event: [Sequence or track name]
MIDI Event: [Program Change]: channel=1, program=32
MIDI Event: [Control Change]: channel=1, c=7, v=90
`parseEvent()`: Error event MSB doesn't match anything (code=b)
Something unexpected happened, so parsing failed
```


## Sources
- [MIDI File Format Specification - Stanford CCRMA](https://ccrma.stanford.edu/~craig/14q/midifile/MidiFileFormat.html)
- [Standard MIDI File Specification](https://midimusic.github.io/tech/midispec.html)