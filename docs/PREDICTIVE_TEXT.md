# CYD predictive typing

Firmware v0.1.122 adds three tappable word suggestions above the landscape
keyboard in Public and Direct messages. Type a prefix such as `mee` to see
completions including **meet** and **meeting**. After a space, the strip offers
likely next words: `On my ` suggests **way**, **phone** and **own**.

Suggestions insert one word at a time. An empty message offers individual
starting words such as **I**, **We** and **The**. There are no quick phrases.
Nothing is accepted automatically; continue typing to ignore a suggestion.
Tapping a suggestion updates the draft and usually adds a space. The existing
Send/Done control still sends the message, and Cancel returns with the draft.

Actual CYD captures of completion and next-word suggestions:

![Word completion on the CYD](images/predictive-v122-completion-normal.png)
![Next-word suggestions on the CYD](images/predictive-v122-next-word-normal.png)

Readable text mode:

![Word completion in Readable mode](images/predictive-v122-completion-readable.png)

The engine uses an English dictionary of 6,021 words plus a small set of
one-word and two-word context rules. It is basic completion and next-word
prediction, with no generative model, typo correction or personalized learning.
All data stays in firmware flash; prediction needs no Wi-Fi, SD files or
additional writes. It does not collect message history.

## Editing and limits

The three suggestion buttons fit above the existing 320 x 156 keyboard;
the keyboard keys retain their previous size. A counter shows UTF-8 bytes
used out of the radio's **233-byte** message limit. Emoji can use more than
one byte, so this counter can differ from the number of visible characters.
Suggestions that would exceed the limit are omitted. A word that fits exactly
is inserted without an extra space. A manually typed draft over the limit is
flagged; the existing send validation still prevents sending it.

Completions follow typed capitalization and replace the word around the cursor,
preserving later text and emoji. Unknown words, mixed callsigns, recipient IDs
and URLs remain freely editable. Recipient and Wi-Fi fields do not show
predictions. Opening a message after editing a recipient no longer applies the
recipient field's nine-character limit to the message draft.

## Reproduction and checks

`src/TextPrediction.h` is the bounded, allocation-free engine.
`src/firmware/TextPredictionUi.inc` integrates it into the real keyboard.
`src/PredictionDictionary.h` is generated from checked-in data; its source,
modifications and CC BY-SA 4.0 attribution are recorded in the
[dictionary notice](../src/vendor/frequencywords/README.md).

```powershell
python tools/build_prediction_dictionary.py --check
.\tools\verify_firmware.ps1
```

The verifier checks dictionary reproduction and compiles assertions covering
single-word suggestions, context, capitalization, mid-word edits, malformed
UTF-8, emoji cursors, stale choices and exact byte limits. Verification firmware
also exposes authenticated `POST /diagnostics/ui-layout` with
`screen=keyboard-tests&font=normal` or `font=readable`. These checks drive the
real LVGL pointer path, preserve message drafts and never send test messages.

Capture the actual landscape screen with the existing inspector:

```powershell
python tools/check_display_layout.py --base-url http://192.168.1.192 --auth-file build/cyd-ota-auth.json --screen keyboard --font normal --case completion --output build/keyboard-layout
```

Other keyboard cases are `next-word`, `empty`, `unicode`, `direct` and
`recipient`. Captures include explicit dimensions and a CRC-checked 320 x 240
RGB565 frame. Inspection endpoints are excluded from production firmware.

## Device verification — December 3, 2026

The v0.1.122 verification image was installed over Wi-Fi and checked on the CYD:

- All 17 composer checks passed in both Normal and Readable modes, including a
  synthetic pointer tap through the actual LVGL input path, next-word insertion,
  cursor edits, capitalization, Unicode byte counts and recipient isolation.
- All 12 landscape captures (six cases in each font mode) passed the native
  layout audit with CRC-verified frames and no overlaps or clipped controls.
- The slowest measured lookup across the keyboard tests was 1,798 microseconds.
- All 28 map checks, 13 coverage checks and 11 grouped UI smoke checks passed.
- Repository, dictionary reproduction, browser and compile-time firmware checks
  passed, along with the 11 Python regression tests.
- GPS retained a valid fix on IO2, the Heltec link remained responsive on
  IO21/IO14, and SD read/block-write/file-write error counters stayed at zero.
  The GPT metadata fingerprint matched the pre-update value.

Test fixtures and font switches are temporary. Original Public and Direct
drafts, recipients and the user's font preference are restored afterward;
the tests do not send chat messages. Raw reports and other captures remain in
ignored `build/predictive-device/`. Production binaries are generated locally
under ignored `dist/` as `s3-lora-interface-predictive-text-v0.1.122-20261203.bin`.
