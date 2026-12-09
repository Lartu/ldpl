# Little programs to try

## Word tally

How often did you write “raptor”? [Word tally](word-tally.ldpl) reads text
and prints each word with the number of times it appears.

From the root of the repository, build and try it like this:

```sh
ldpl examples/word-tally.ldpl
printf 'Raptor  triceratops\nraptor\n' | ./examples/word-tally-bin
```

You should see:

```text
raptor 2
triceratops 1
```

You can also use your own file. The `<` tells the shell to feed the file
to the program.

```sh
./examples/word-tally-bin < notes.txt
```

The program splits text at spaces, tabs, and line breaks. It counts ASCII
uppercase and lowercase letters together and keeps punctuation attached,
so `raptor` and `raptor!` are two different entries.

The words go into a list first. Then each word becomes a key in a map,
and its count goes up every time the word appears. Try changing the last
`PRINT` to show the count before the word.
