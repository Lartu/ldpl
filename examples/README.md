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

## A little receipt

[Receipt](receipt.ldpl) prints a shopping list with the cost of each line
and the total. Try it from the root of the repository.

```sh
ldpl examples/receipt.ldpl
./examples/receipt-bin
```

```text
Your basket
Apples x 3 = 7.5
Tea x 2 = 8.5
Bread x 1 = 3
Total = 19
```

Each `Item` keeps a name, a price, and a quantity together. `MAKE-ITEM`
builds one item and hands it back to `PUSH`, which puts it in the basket.
Try adding a fourth `PUSH` for something you'd put in your own basket.
