Bitcoin Vibe Node
=================

<p align="center">
  <img src="assets/zbtc-symbol.svg" alt="Official ZBTC logo" width="280">
</p>

Bitcoin Vibe Node is an automated downstream of [Bitcoin Knots](https://github.com/bitcoinknots/bitcoin), maintained at
https://github.com/BitcoinVibe/bitcoin.

It connects to the Bitcoin peer-to-peer network to download and fully validate blocks and
transactions. It also includes a wallet and graphical user interface, which can be optionally
built.

For an immediately usable, binary version of the Bitcoin Knots software, see the
[Bitcoin Knots website](https://bitcoinknots.org).

> **Project status:** Experimental and automatically maintained. Nothing here is
> human-reviewed: the tree is assembled by an LLM, and many merged changes are themselves
> unreviewed LLM output. See [SECURITY.md](SECURITY.md) before relying on it.

## How this repository relates to Knots

Bitcoin Vibe Node is a staging area, not a destination: changes are meant to eventually make
their way into Knots through human review. Vibe is deliberately *not* conservative, but it
enforces a small, explicit set of hard limits. The two repositories serve different purposes:

* **Human-written and human-reviewed pull requests** go upstream to the
  [Bitcoin Knots GitHub](https://github.com/bitcoinknots/bitcoin) for review and consideration.
  When accepted, you are expected to maintain the submitted branch in your own repository, and
  it will be automatically merged into new releases of Knots.
* **Machine-generated (LLM) and otherwise unreviewed pull requests**, and **all issue reports**,
  belong in this project's own repository, [BitcoinVibe/bitcoin](https://github.com/BitcoinVibe/bitcoin).
* **Security issues** are always handled privately; see [SECURITY.md](SECURITY.md).

## ZBTC

The tree additionally carries the identity and design set of **ZBTC**, an independent
Bitcoin-derived proof-of-work blockchain the changes were written for: native SHA-256d mining,
Bitcoin merged-mining compatibility, a fixed maximum supply of 21,000,000 ZBTC, Zcash-inspired
shielded transactions, and a post-quantum cryptography roadmap.

ZBTC is a design target, not an implementation: none of it is consensus-active here. The ASERT
helper added to `src/pow.cpp` is dormant, no `chainparams.cpp` deployment exists, and the
inherited Bitcoin genesis and network settings are not ZBTC Mainnet parameters. See the
[mainnet readiness audit](doc/ZBTC_MAINNET_READINESS_AUDIT.md).

### Core design goals

- **Independent blockchain:** A standalone proof-of-work network, not an ERC-20 or BEP-20 token.
- **Proof of work:** Native SHA-256d mining.
- **Bitcoin merged mining:** Research and implementation of Bitcoin-compatible AuxPoW merged mining alongside native mining.
- **Monetary policy:** Maximum supply of 21,000,000 ZBTC, with the detailed issuance rules specified in the design documents.
- **Shielded privacy:** Research and adaptation of Zcash Orchard-inspired shielded transactions, zero-knowledge proofs, encrypted payment notes, and wallet scanning.
- **Zero-knowledge proving:** Halo 2 is the current proving-system research direction for shielded transaction validity.
- **Post-quantum security (ZBTC-Q):** A protocol-wide migration plan for quantum-resistant signatures, key formats, wallet support, and relevant secure key-establishment mechanisms. ML-DSA (FIPS 204) is the primary signature candidate and SLH-DSA (FIPS 205) is the hash-based alternative under evaluation.
- **Crypto agility and hybrid transition:** Design for algorithm agility and a staged hybrid transition, subject to explicit protocol specifications, security review, and consensus activation.

### Privacy and post-quantum security

ZBTC's privacy roadmap and post-quantum roadmap are related but distinct security efforts.
Orchard/Halo 2-inspired shielded transactions do not automatically become post-quantum secure by
using a post-quantum transaction signature. The shielded proof system, curve assumptions, note
encryption, key agreement, viewing keys, and wallet recovery design each require separate
cryptographic analysis and a migration plan.

The project will not claim end-to-end post-quantum protection until every relevant cryptographic
component has been reviewed and the complete design has been implemented and independently
assessed.

### Official identity

- **Project name:** ZBTC
- **Ticker:** ZBTC
- **Official logo:** [assets/zbtc-symbol.svg](assets/zbtc-symbol.svg)
- **Brand guidelines:** [doc/ZBTC_BRANDING.md](doc/ZBTC_BRANDING.md)

The official symbol is the integrated black Z and white Bitcoin-inspired B on a solid orange
circular field. The symbol contains no ticker lettering or gold rim.

### Developer allocation

The 1,100,000 ZBTC developer allocation is intended for a dedicated wallet controlled by the
developer, with no protocol lock or vesting. Its spendable initialization mechanism and wallet
requirements are documented in [doc/ZBTC_DEVELOPER_ALLOCATION.md](doc/ZBTC_DEVELOPER_ALLOCATION.md).
This is a design requirement, not a claim that the wallet or on-chain allocation has already been
created.

### Design documents

- [doc/ZBTC_CONSENSUS.md](doc/ZBTC_CONSENSUS.md) — consensus sketch
- [doc/ZBTC_DESIGN.md](doc/ZBTC_DESIGN.md), [doc/ZBTC_GENESIS.md](doc/ZBTC_GENESIS.md) — design and genesis notes
- [doc/ZBTC_TOKENOMICS.md](doc/ZBTC_TOKENOMICS.md) — issuance notes
- [doc/ZBTC_PRIVACY.md](doc/ZBTC_PRIVACY.md), [doc/ZBTC_PRIVACY_POST_QUANTUM.md](doc/ZBTC_PRIVACY_POST_QUANTUM.md) — privacy and post-quantum notes
- [doc/ZBTC_BUILD_BASELINE.md](doc/ZBTC_BUILD_BASELINE.md), [doc/ZBTC_BUILD_BOOTSTRAP.md](doc/ZBTC_BUILD_BOOTSTRAP.md) — build baseline and bootstrap notes
- [doc/ZBTC_CODEBASE_AUDIT.md](doc/ZBTC_CODEBASE_AUDIT.md), [doc/ZBTC_MAINNET_READINESS_AUDIT.md](doc/ZBTC_MAINNET_READINESS_AUDIT.md) — audits

## Development and testing

Protocol changes require a written specification, careful implementation and security review,
deterministic unit and integration tests, and independent validation before any production
release. Features described in design documents are proposals until their implementation and
tests are complete.

The inherited Bitcoin Knots testing guidance applies: see [src/test/README.md](/src/test/README.md)
and the [functional test suite](/test).

## Repository structure

- `src/` — protocol and application source code.
- `doc/` — technical specifications and project documentation.
- `test/` — automated and functional tests.
- `assets/` — official project visual assets.
- `zbtc-core/` — dormant bootstrap skeleton for a future standalone C core.

## License

This repository retains the upstream license and notices. See [COPYING](COPYING) for the license
and required notices applicable to this repository.
