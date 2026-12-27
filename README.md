PiArtFrame is a C++ port of [runezor/PiArtFrame](https://github.com/runezor/PiArtFrame), originally ported by [kevlol](https://github.com/kevlol). It displays black-and-white fractal close-ups on a Waveshare e-paper panel.

> [!NOTE]
> For more details, see this post on my blog: [cPiArtFrame | etcetera](https://giuliomagnifico.blog/post/2024-09-13-cpiartframe/)

### Rendering details 

| Branch | How it explores |
| --- | --- |
| [Mandelbrot](https://github.com/giuliomagnifico/PiArtFrame-CPP/tree/mandelbrot-set) | Visits all five regions in random order each cycle, varying the center and zoom around these starting points `(x, y)`:<br>**A** `(-1.399, 0.013)`, `(-1.394, 0.014)` or `(-1.402, 0.006)`<br>**B** `(-1.352458, 0.065328)`<br>**C** `(-1.251328, 0.111929)`<br>**D** `(-1.195898, 0.184353)`<br>**F** `(-0.145339, 0.842542)` |
| [Julia set](https://github.com/giuliomagnifico/PiArtFrame-CPP/tree/julia-set) | Randomly varies the center and zoom around `z = -1`, keeping `c = -0.8 + 0.145i` fixed. |

## Final result

![final-2](https://github.com/user-attachments/assets/f3e66f7a-36e1-498d-a780-91780960e283)


## Requirement

- Raspberry PI (Zero 2)
- Waveshare 7.5" 800x480px e-ink display: [Link](https://www.google.com/search?q=Waveshare%207.5%22%20800x480px)
- 10x15cm frame, I used [this one](https://amzn.eu/d/ixgJbUD) from Amazon Basics
  
## Install

First, you need to enable the `SPI interface` so the Raspberry Pi can connect to the display. Usually by running:

```
raspi-config
Interfacing Options -> SPI -> Yes - enable SPI interface
```
On DietPi is under:

```
dietpi-config
Advanced Options -> SPI state -> Turn ON
```

After that, you'll need to install some software based on your PI OS. I'm using DietPi, so I used:

```
apt install gcc g++ make liblgpio-dev -y
```
To install and run this project, just download it:
```
git clone --branch mandelbrot-set https://github.com/giuliomagnifico/PiArtFrame-CPP.git

```
`cd` intro the folder *PiArtFrame-CPP* and launch the `config.sh` file using:
```
bash config.sh
```
It will ask you how many minutes you want between creating new images on the display (default is 15). After that, it will compile the code with your settings and add the command to launch PiArtFrame at every reboot.

### Render the Julia instead of Mandelbrot

If you want to use the [Julia set](https://en.wikipedia.org/wiki/Julia_set) fractal instead of the Mandelbrot, do the same steps but using the "julia-set" branch:

```
git clone --branch julia-set https://github.com/giuliomagnifico/PiArtFrame-CPP.git
```

and 

```
bash config.sh
```

Enjoy the fractals!

## Assembly

![Assembly](https://github.com/user-attachments/assets/898496b8-f1ad-42d0-9bd6-e00dbd6262c4)

![final](https://github.com/user-attachments/assets/e1d2aff0-ee0a-43dc-ba22-1317128ee467)

### Tips


This project includes the driver for the Waveshare 7.5-inch V2 monochrome e-paper display (800 × 480). To adapt it to another Waveshare model, get the matching C driver from the [Waveshare e-Paper repository](https://github.com/waveshareteam/e-Paper/tree/master/RaspberryPi_JetsonNano/c/lib/e-Paper), add its `.c` and `.h` files, and update [main.c](main.c) and the [Makefile](Makefile) for that driver.


### Warning

The display's ribbon cable is very fragile. I've already broken one display by straining the connector, so I recommend putting a piece of tape on the cable:
 
<img width="6058" height="4032" alt="fix nastro-optimized" src="https://github.com/user-attachments/assets/4c4800c6-00a9-4aa8-92fc-73bbedffcb20" />
