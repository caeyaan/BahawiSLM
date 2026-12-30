# Training set files syntax

Whitespace is ignored, and unkown characters too.

All caps are **special tokens**, while lowercase words are **normal words**.

### File extension

I choosed a `.t` for simplicity (and not having the spell-checker), but you can use another plain text format as well (`.txt`, `.md`), as long as you follow the syntax.

## Special tokens

* `BEGIN`: marks the start of a conversation
* `ENOUGH`: marks the end of a conversation
* `USER`, `AI`: mark the beginning of the message of the user and the AI respectively.
* `END`: mark the end of a single message.
And for "tone" (expected at the end):
* `!`: marks an exlamation
* `?`: marks a question

> [!NOTE]
> All tokens are separated with at least one whitespace character.

## Example (in Bahawi)

Indentation here is optional.
```txt
BEGIN
    USER    ti !
    END

    AI      ti !
            ka pe ma lahe ?
    END
ENOUGH
```

----------

## Tokens values

Here's each token's ID as decimal:
* `1` BEGIN
* `2` END
* `3` USER
* `4` AI
* `5` ti
* `6` da
* `7` ma
* `8` ka
* `9` le
* `10` ta
* `11` sha
* `12` mala
* `13` tasha
* `14` kawa
* `15` hatala
* `16` tike
* `17` kilini
* `18` tehika
* `19` shide
* `20` lani
* `21` lame
* `22` laka
* `23` timi
* `24` kani
* `25` dima
* `26` naba
* `27` tapali
* `28` dala
* `29` pe
* `30` teba
* `31` lahe
* `32` haha
* `33` neta
* `34` basha
* `35` hako
* `36` pata
* `37` beshe
* `38` na
* `39` ba
* `40` ra
* `41` !
* `41` ?
* `42` ENOUGH
