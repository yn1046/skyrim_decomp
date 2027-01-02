# 0xe6e0b0 GFxFontCache::dtor_deleting

<!-- tags: construct/destructor, wall/inlining, construct/loop -->

- Function: 0xe6e0b0 GFxFontCache::dtor_deleting
- Label: CRASHLOGGER_PDB(59818@2026.10.24)
- Outcome: fixed
- Cause: operand-order
- Best score: 476/476
- Attempts: two earlier give-up records

## What differed

Two memory operands had base and index exchanged in the loop that empties the hash table at `0xD60`. The addresses inside the two glyph rasterizers differed too.

## Spellings tried that did not help

- Define the destructor of the cache outside the class, or write the loop directly in the destructor of the set.
- Free the table through a static function, or walk it with a pointer to the entry.
- Give the extra level to the table at `0xD20` instead, or call `hash.Clear()` directly from the destructor of the map.

## Spelling that fixed it

The table at `0xD60` is a map: its destructor calls its own `Clear`, which calls `Clear` of the set inside. The table at `0xD20` stays a plain set. The number of inlined member calls around a loop decides which register is the base.

Each rasterizer begins eight bytes before its first array, at `0xDA8` and `0xE18`. The start of a member object matters even when its parts keep their addresses.

```cpp
~FontCacheMap() { Clear(); }
void Clear() { hash.Clear(); }
```
