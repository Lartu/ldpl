### Hello there!

Welcome to the LDPL contributors guide, thank you for being here! This guide will tell you all you need to know in order to contribute to the LDPL project.

### Who can contribute to LDPL?

Anyone can contribute to the LDPL project! As stated on the README.md file, we accept all kinds of contributions anyone can make. From adding statements to the language (that's in fact really easy!) to fixing bugs, adding issues, writing examples, documentation writing some software in LDPL, etc. Anything you consider will make the project grow and better, you are welcome to contribute it. Even a simple drawing or telling your friends about LDPL!

### What do I need to know to contribute to LDPL?

Please take a moment to familiarize yourself with the [Code of Conduct](CODE_OF_CONDUCT.md) (you are expected to follow it) and the [LDPL handbook](DOCUMENTATION.md) (not really a *must*, but that's where the language is documented).

C++ knowledge is a must if you want to contribute to the compiler code, and LDPL knowledge is a must if you want to write examples or LDPL software. Drawing is not really a must if you want to submit a drawing, but you may get better results if you know how to draw. We'll love your art anyway, though.

### Will you accept my pull request?

We tend to accept most pull requests, unless they break the language in some way or another. In that case, we'll discuss with you what can be done to have it accepted. We wouldn't like your hard made contribution to go to waste!

### Steps for creating good issues or pull requests.

If you're adding a feature to the compiler, start in [`src/ldpl.cpp`](src/ldpl.cpp). It reads source files and runs the C++ compiler. The statement handlers live in [`src/aux/aux_compile_line.cpp`](src/aux/aux_compile_line.cpp), and the functions used by compiled programs live in [`src/ldpl_lib/ldpl_lib.cpp`](src/ldpl_lib/ldpl_lib.cpp).

The statement compiler is still mostly one big chain of `if` statements. Take a look at the ones that are already there if you want to add one. **Test your new statements** before submitting them, please! Build with `make`, run the test suites with `make test`, and keep the compiler and runtime compatible with C++11.

If you are writing documentation, try to make it as clear as possible. It's nice when you don't know nothing about a certain technology and you find a tutorial that explains everything from the ground up in a way you can understand without reading pages and pages of man documentation and shady html files. You love the guy who wrote that tutorial. Be that guy.

Edit the chapters in [`docs/`](docs), then run `docs/build-single-file.sh` followed by `docs/build-text-file.rb` from the repository root. You'll need Ruby for the second command. Try running the examples yourself, and include both rebuilt editions in your pull request.

If you are writing LDPL examples, please comment them. Comment every line if you deem it necessary. But make them as clear as possible.

If you are writing LDPL software, please try to make your code clear as well. It's your code, though, we won't bite you if you don't want to make it nice.

If you are submiting issues, PLEASE be as clear as possible. Tell us where the error happened, tell us what were you doing, what code triggered it, etc. It just doesn't work when someone posts "please fix this function it doesn't work thx bye".

If you are submiting a drawing, feel free to take any artistic license you like. "Look mom, I drew the LDPL dinosaur!".

If you are submiting LDPL fanfiction, please ask yourself why am I doing this. Then kindly create a pull request.

### Links to external documentation, mailing lists, or a code of conduct.

- Official LDPL Website: [https://www.ldpl-lang.org/](https://www.ldpl-lang.org/)
- LDPL Handbook: [Markdown](DOCUMENTATION.md) and [plain text](DOCUMENTATION.txt)
- LDPL Reddit Community: [https://reddit.com/r/ldpl](https://reddit.com/r/ldpl)
- [LDPL on Telegram](https://t.me/ldpllang)
- [Dinosaur Tamers Code](CODE_OF_CONDUCT.md)
- You can also send me an email at *mdelrio (at) dc.uba.ar*.
