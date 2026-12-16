# Lab 9 — Variant 6 (strings)

Student: Shmakov Maksym, group IPZ-13

> Restrictions for both tasks: the use of STL, `std::string` class methods and iterators is forbidden. Functions from `string.h`, `ctype.h` and `stdlib.h` are allowed.

## Task 6.1 — Basic string operations using `string.h`
Enter a string of characters from the keyboard, including punctuation (spaces, commas and periods). Provide a menu to perform the following actions:

1. Extract the words from the string and count them (words are tokens that do not contain punctuation characters inside).
2. Split every second word into syllables, taking vowels and consonants into account.
3. Remove one-syllable words from the string and replace two-syllable words with the string `"..."`.

Print the array of words, their count, the words split into syllables, and the transformed string.

## Task 6.2 — Processing texts represented as arrays of strings
Enter a text of `n` lines of characters from the keyboard. Enter the topic of the text as a separate sentence.

1. Determine the keywords in the text that correspond to the given topic. Words are tokens that do not contain punctuation characters inside. Use a simplified frequency algorithm (TF) that compares word stems by a common prefix.
2. Generate acronyms (words made of the first letters of the keywords) from the keywords.
3. Count the number of acronyms and choose the best one.
   - Criterion of the best acronym: the largest total weight of the used keywords; if equal — better pronounceability (more alternations of vowels and consonants).

Example input:

```
3
Система збору метрик збирає метрики сервера. Метрики зберігаються у базі.
Сервер надсилає дані сервісу моніторингу. Система моніторингу аналізує дані.
Моніторинг і метрики допомагають системі.
Моніторинг системи збору метрик
```
