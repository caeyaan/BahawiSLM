# BahawiSLM

A **Small Language Model** that speaks **Bahawi**, a 36-words conlang I made, all with an engine I made in C :)

----------

## Trainer

The trainer literally just trains the model, and output the model's weights.
You can use the trainer more than once, specify the number of training cycles etc.

For printing option help, do `trainer -h`.

> [!NOTE]
> I recommend you make a small script that trains a model a few times with the trainer, sleeps a second and repeats the loop. This way you can try a model on any computer without making it sweat, for a long period of time.


**Example**:
I currently added `text8_first_10kb` for testing. You can then train the model like this:
```sh
./build/BahawiSLM -vt 80 -d Dataset/text8_first_10kb.txt -w Weights/debug.gbml -o Weights/debug.gbml
```

![SCREENSHOT](./docs/BahawiSLM_screenshoot.jpg)

## Cli

Small interface that let's you talk to the model! Usage:
```sh
./build/BahawiCLI -w Weights/villager.gbml -l 20 -e 70
```

* `-w` is the model's weights path
* `-l` sets the max token output number (default is 100)
* `-e` sets the max accepted error (default is 50)

Consider setting the max accepted error to a higher number, like 100, if the model doesn't talk. Ideally it should be as low as possible though.

----------

## Dataset

Written by hand by:
- Caeyaan (me)

(No AI used for dataset generation.)

### Bahawi Language

Read the [Bahawi page](./docs/Bahawi.md) for more info about the language itself.

### Dataset development

Currently the datasets are pretty barebones.
Datasets:
1. "[Villager](Dataset/villager.t)": simulates conversations between the user and some tribal villager. (***Progress: ~0.2%***)
1. "[Say hi](Dataset/SayHi.t)": makes the model always reply with "ti" (***Progress: ~5%***)


----------

# About the project

### AI-generated code

Generally not used here. I never copy paste code, and I'm avoiding asking ai any questions entirely. I know enough C to make a shitty language model :)
With that said, I did use AI for debugging a couple of things and writing the error math in the trainer.
