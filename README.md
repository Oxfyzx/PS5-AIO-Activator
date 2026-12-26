# PS5-AIO-Activator — GitHub Actions starter

This repository starter builds a **minimal PS5 ELF smoke test** using the
public [PS5 Payload SDK](https://github.com/ps5-payload-dev/sdk).

## What this build does

- Compiles `PS5-AIO-Activator.elf` with GitHub Actions.
- When loaded by a compatible ELF loader, it requests a PS5 system notification.
- Uploads the ELF and SHA-256 checksum as a GitHub Actions artifact.

## What it does NOT do yet

- It is **not** the finished blue/black AIO interface.
- It does not load, embed, or initialize kstuff.
- It does not activate accounts, forge PSN credentials, or bypass Sony sign-in.
- A successful CI build does not prove runtime compatibility on a PS5.

The PS5 Payload SDK describes itself as an SDK for payloads running on exploited
PS5 systems and documents compatible ELF loaders. This starter is deliberately
limited to a harmless notification test while the actual AIO UI and supported
account-management functions are designed.

## Build in GitHub

1. Upload these files to the root of your `Oxfyzx/PS5-AIO-Activator` repository.
2. Open **Actions** and enable workflows if GitHub asks.
3. Run **PS5 ELF build**, or push a commit to `main`.
4. Open the successful run and download the `PS5-AIO-Activator-starter` artifact.

## SDK version

The workflow pins `ps5-payload-dev/sdk` to tag `v0.50` for reproducibility.
Review the SDK's release notes before changing the version.

## Local build

Install the SDK and its host dependencies following the upstream SDK README,
then set `PS5_PAYLOAD_SDK` and run:

```sh
make clean all
```

## License and attribution

The notification example is adapted from the public `ps5-payload-dev/sdk`
`hello_world` sample, Copyright (C) 2023 John Törnblom, distributed under
GPL-3.0-or-later. See the upstream SDK repository for its license and notices.
