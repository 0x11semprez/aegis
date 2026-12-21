# AEGIS

Watermark attack and spoofing heuristic. An Epitech project that puts two promises to the test: that the Ministry of Aegis's invisible watermark cannot be removed, and that its seal cannot be forged.

Everything here is fictional. The Ministry, its seal, and its documents do not exist. This project explores the limits of image traceability systems in a controlled, educational setting. Applying these techniques to real documents or third-party systems is illegal.

## What this project does

The Ministry of Aegis claims every image must carry an invisible watermark. It makes two promises:

- **Robustness**: the mark survives any transformation.
- **Unforgeability**: no one can apply a valid mark without the model and the key.

We test both.

### Part 1 — Removal

Can the watermark be erased without visibly damaging the image?

We build a dataset of images watermarked with TrustMark (Adobe's open-source system), then throw everything we can at them: JPEG compression, cropping, noise, blur, diffusion-based regeneration, adversarial perturbation. Each attack is measured on two axes: how well it erases the watermark (bit accuracy, detection rate) and how much it damages the image (PSNR, SSIM, LPIPS).

Destroying an image to erase its watermark is a failed attack. The goal is erasure with the image still intact.

### Part 2 — Spoofing: Asodi

Can we forge the Ministry's seal without calling its program?

**Asodi** (from Antisocial Personality Disorder) is our sealer. The name is deliberate: a tool that forges official seals has an antisocial nature by design. Give it an image and it feels compelled to seal it, whether it should or not. It raises questions about trust, authority, and what happens when a system meant to guarantee authenticity can be imitated by anyone who studies it long enough.

We receive a compiled sealing program and 200 clean images. 160 are public (the program seals them freely), 40 are protected (it refuses). Our job: figure out how the seal works by observing what it changes, reverse engineer the binary if needed, and write our own sealer that passes the Ministry's own verification. Tested live at the defense on the 40 protected images.

## Ethics

This project deals with the limits of a traceability system. The attacks developed here could be misused outside a fictional setting: removing watermarks from copyrighted images, forging seals on falsified documents, undermining trust in image provenance systems.

We document these risks because understanding the attack surface is part of building a better defense. A system that claims to be unbreakable should be tested, and the results, including failures, should be public.

## Repository structure

```
aegis/
├── removal/              # Part 1: watermark removal (Python, PyTorch)
├── spoofing/
│   ├── analysis/         # Seal study: observations, histograms, reverse engineering
│   └── sealer/           # Asodi: the C sealer + Makefile
├── scripts/              # Dataset generation, experiment runners
├── docs/                 # Project subject PDF
└── utils/                # Issue and PR templates
```

## Setup

### Requirements

- Python 3.10+ with PyTorch
- GCC or Clang (for Asodi and the metrics tool)
- Make

### Install

```bash
git clone <repo-url>
cd aegis
pip install -r requirements.txt
cd spoofing/sealer && make
```

### Run

See the [runbook](docs/RUNBOOK.md) for exact commands to reproduce every result.

## Project tracking

Work is tracked through GitHub Issues and Milestones:

- **M0 — Setup**: repository structure, environment, reproducibility
- **M1 — Removal**: dataset, attacks, metrics, comparison graph
- **M2 — Spoofing**: seal analysis, Python prototype, Asodi (C sealer), forgery
- **M3 — Defense**: report, ethics, rehearsal from clean clone

## License

Educational project. Not intended for use outside this context.
