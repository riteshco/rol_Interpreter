# ROL
Interpreted language (dynamically typed) written in C++ (in progress)

## Get started

```console
$ make
```

- Start REPL
```console
$ ./rol
```

- run the example script
```console
$ ./rol hello.rol
```

## Syntax

- Arithmetic and logical Operations
```console
$ 5 + 3;
$ 5 and true;
```

- print (as internal keyword)
```console
$ print "Hello, World";
```

- Variable declarations:
```console
$ var a = "regie";
```

- If/else statements:
```console
$ var have_a_job = false;
$ if(have_a_job) {
$ print "Not possible :( ";
$ } else {
$ print "I am poor";
$ }
```

- For and While loops (same a C derived languages)
```console
$ for(var i = 0; i < 20; i = i + 1) {
$ print i;
$ }
```
