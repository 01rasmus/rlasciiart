# 🎨 rlasciiart
A CLI tool to quickly convert images into ASCII art.

## How to Use
Using the tool is simple. Running the `--help` command displays the following:
```
usage: rlasciiart <image> <size> <palette>
```
The tool will output the ASCII art into `stdout`.

For example, this command of a dinosaur image I have:
```sh
rlasciiart dino.jpg 48 " .:+*#"
```
Produces this image:
```
                                   ::++*+*++..  
                                 .++****#*****+.
                                 :*************+
                                .+******+++:+::.
                                .+*****.        
                          ...:.::*****.         
                 ....:++++:++********:          
              ..:++:+***+:++++*******:   ....   
            .:++*++:+****++*+**#*#****+.:++:+:. 
          .++*+::.:+***#****+*****+..+***:   :*.
       .:++:..   .+****#*****+***:::: ..     .++
    .:::..     .+++**+:.:.+**#*::..+*+:       . 
 .::...       :***++:.   .*#*+:     +***:       
..           :*+:.       +#*:      .+:*+:       
             +*+         +**.     .:..+.        
            .*#*++:.     :***:.       .         
            :+****+.      +*****+:::            
             .:....        ::++++*+:.           
```

## How to Build
The library can be built as a standalone executable with the following command on linux:
```sh
cc -Iinclude main.c $(find ./src -name "*.c") -O3 -lm -o rlasciiart
```
It can be installed like so:
```sh
cc -Iinclude main.c $(find ./src -name "*.c") -O3 -lm -o ~/.local/bin/rlasciiart
```
It can also be used as a library. In that case, only the files in the `src` needs to be compiled.  
For example, it can be compiled into a shared library like this:
```sh
cc -Iinclude -shared -fPIC $(find ./src -name "*.c") -O3 -lm -o librlasciiart.so
```
Altough just including all the source files inside the `src` folder into your build system is probably sufficient.

## References
- The [stb](https://github.com/nothings/stb) repo for the `stb_image.h` library.
- The [stb_image_resize](https://github.com/nothings/stb_image_resize) repo for the `stb_image_resize2.h` library.
- [Ascii Magic](https://www.ascii-magic.com/blog/floyd-steinberg-dithering) for a reference on how to implement Floyd-Steinberg dithering.
