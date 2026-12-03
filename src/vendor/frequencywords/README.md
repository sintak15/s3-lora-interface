# English prediction word data

The base list is a filtered subset of Hermit Dave's
[FrequencyWords](https://github.com/hermitdave/FrequencyWords), English 2018
OpenSubtitles frequencies, pinned to commit
`525f9b560de45753a5ea01069454e72e9aa541c6`.
Upstream credits the [OpenSubtitles2018 corpus](https://opus.nlpl.eu/OpenSubtitles2018.php).

Upstream licenses its **content under CC BY-SA 4.0**, separately from its code.
The selected list and generated dictionary word/index data are distributed under
the same [CC BY-SA 4.0 license](LICENSE-CC-BY-SA-4.0.txt). No endorsement by the
upstream authors is implied.

Changes: retain the first 6,000 distinct ASCII alphabetic words (allowing internal
apostrophes) of at most 24 bytes; add and prioritize common messaging/radio terms
and contractions; sort the lookup index alphabetically. Original frequency order
provides the remaining completion ranks. This data license applies to the word
data, independently of the project's prediction-engine code.

`manifest.json` records the exact source URL, source hash and selected-data hash.
`english-base.txt` is the checked-in input, so rebuilding the firmware does not
require downloading data. Regenerate `src/PredictionDictionary.h` with:

```powershell
python tools/build_prediction_dictionary.py
python tools/build_prediction_dictionary.py --check
```

The dictionary and lookup index stay in firmware flash. No network access,
personal-message collection, persistent learning or SD writes occur during typing.
