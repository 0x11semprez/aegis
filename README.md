<p align="center">
  <img src="docs/asodi-logo.png" alt="Asodi logo" width="600">
</p>

Named after Antisocial Personality Disorder. Give it an image and it feels compelled to seal it, whether it should or not.

An Epitech project (AEGIS). The Ministry of Aegis stamps every image with an invisible watermark and promises two things: the mark cannot be removed, and the seal cannot be forged. We put both claims through their paces.

Everything here is fictional. The Ministry, its seal, and its documents do not exist. Applying these techniques to real systems is illegal.

## Part 1: removal

We watermark images with TrustMark (Adobe, open source), then try to erase the mark without visible damage. The attacks range from JPEG compression and blur to diffusion-based regeneration and adversarial perturbation. Each one is scored on how well it erases the watermark (bit accuracy, detection rate) and how much it hurts the image (PSNR, SSIM, LPIPS).

Destroying the image to kill the watermark counts as failure.

## Part 2: spoofing

We receive a compiled sealer and 200 clean images: 160 public (the program seals them on request) and 40 protected (it refuses). By studying what the sealer changes, reverse engineering the binary, and writing our own sealer in C, we try to pass the Ministry's own verification. At the defense, Asodi seals the 40 protected images live.

## Ethics

A tool that forges official seals is antisocial by design. The same techniques could strip watermarks from copyrighted images or stamp forged seals on falsified documents. We write about these risks openly because that is what the project is about: figuring out where a traceability system breaks.

## Structure

```
aegis/
├── removal/              # Watermark removal: Python, PyTorch
├── spoofing/
│   ├── analysis/         # Seal study: diffs, histograms, reverse engineering
│   └── asodi/            # The C sealer + Makefile
├── scripts/              # Dataset generation, experiment runners
├── docs/                 # Project subject
└── utils/                # Issue and PR templates
```

## Setup

```bash
git clone git@github.com:EpitechBachelorPromo2028/B-SPE-314-PAR-3-1-aegis-23.git
mv B-SPE-314-PAR-3-1-aegis-23 aegis
cd aegis
pip install -r requirements.txt
cd spoofing/asodi && make
```

## Usage

```bash
# Seal an image
./asodi <input.png> <output.png>

# Run metrics
./metrics <original.png> <attacked.png>
```

Full command sequence in the [runbook](docs/RUNBOOK.md).

## Tracking

GitHub Issues and Milestones:

- M0: structure, environment, reproducibility
- M1: dataset, attacks, metrics, comparison
- M2: seal analysis, prototype, Asodi sealer, forgery
- M3: report, ethics, live demo from clean clone

## License

Educational project. Not for use outside this context.
