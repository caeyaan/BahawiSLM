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
