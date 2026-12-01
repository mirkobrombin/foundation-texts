# texts

Text helpers and an indexed list of texts for Foundation programs.

- `List` keeps texts in order. `At` reaches any of them without walking the ones before it, and
  `Find`, `FindFrom` and `Contains` look one up with a single search. `Sorted`, `Without`,
  `WithoutAt` and `WithAt` return new lists.
- `Fields`, `Lines` and `Split` cut a text into a `List`; `Join` puts one back together.
- `ParseUnsigned` reads an unsigned number in a base and `FormatUnsigned` writes one, as Go's
  `strconv.ParseUint` and `strconv.FormatUint` do, with the same error messages.
- `Hex` writes bytes as hexadecimal and `FromHex` reads them back, failing with the messages of
  Go's `encoding/hex`.
- `TrimSpace` trims any white space as Go does; `Lossy` makes text of bytes, writing U+FFFD for
  each run that is not UTF-8, and `MadeValid` writes one for each such byte, as GLib's
  `g_utf8_make_valid` does.
- `CleanPath` and `JoinPath` clean and join paths as Go's `path.Clean` and `filepath.Join` do,
  and `IsLocalPath` tells a path that stays beneath its directory as `filepath.IsLocal` does.
- `EscapeURLPath` and `UnescapeURLPath` write and read the path of a URL as Go's `net/url` does.
- `Cut`, `Trim`, `Lower`, `Replace`, `PadLeft` and `PadRight` work on one text.
- `List.Is` compares a name where it lies, without copying it; `List.Set` replaces one.
- `RuneAt` reads one character, `FromCode` writes one, and `IsLetter`, `IsDigit`, `IsNumber`,
  `IsSpace`, `IsControl`, `IsPrintable` and `IsAlphanumeric` classify a code point in any script. `InRanges` looks
  one up in a table of ranges of its own.
- `Quoted` and `QuotedRune` write a value the way a message shows what it refuses; `JSONText`
  writes a JSON string.
- `ByteAt` and `Slice` are the total forms of the standard ones: out of range gives zero or an
  empty text instead of an error.

## Use

```
dependency texts ^0.1.0 registry foundation
```

```foundation
import texts

fn names(line String) String {
    const words = texts.Fields(line).Sorted()
    texts.Join(words, ", ")
}
```

## License

MIT OR Apache-2.0.
