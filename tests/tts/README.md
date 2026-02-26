# A Work-In-Progress Text-To-Speech Program
The goal is to generate human-like vocal sounds using wave synthesis, allowing the main project to eventually support sung *lyrics*.

At the current stage:
- Vowel sounds are reasonably convincing.
- Most consonant phonemes are still incomplete or inaccurate.
- The project is highly experimental and may undergo major rewrites.


## Compilation
Running the MakeFile builds the executable `formants`.
```bash
$ make -f ttsMakeFile
```

## Usage
At the moment, the program has no configurable input. Simply run:
```bash
$ ./formants
Duration: 4.07, samples: 179487
```
It generates a `test.wav` file that's supposed to sound like the phrase "You are my only memory" (Contains just the sounds it can produce relatively well).

## Sources
- [Bisqwit](https://www.youtube.com/@Bisqwit) on youtube had a very helpful [video](https://www.youtube.com/watch?v=Jcymn3RGkF4) on this subject.
- [Formant - Wikipedia](https://en.wikipedia.org/wiki/Formant)