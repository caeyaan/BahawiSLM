# BahawiSLM

A **Small Language Model** that speaks **Bahawi**, a 36-words conlang I made, all with an engine I made in C :)

## Dataset

Written by hand by:
- Caeyaan (me)

### Bahawi Language

Read the Bahawi page for more info about the language itself.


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

## Inference

Not started yet. Will do the guessing work using the weights and the input.

## Cli

Not started yet. Will simply interface the user with the inference, and translate token IDs into words and vice-versa.

----------

# About the project

### AI-generated code

Generally not used here. I never copy paste code, and I'm avoiding asking ai any questions entirely. I know enough C to make a shitty language model :)

Though I shall admit that for the training maths I needed a lot of help for AI. I tried writing formulas down, making graphs etc. but I reached a point were my knowledge hit a wall, so I asked an AI to fix the maths in the for loops for the training part, and I also used it for checking result coherence.
