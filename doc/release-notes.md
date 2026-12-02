Bitcoin Vibe Node version 29.5.1.knots20260508.vibe20261130 is now available.

Bitcoin Vibe Node ("Vibe") is an automated, LLM-maintained downstream derivative
of Bitcoin Knots. Every Vibe release is based on the corresponding Knots release
and adds changes that have not (yet) been merged upstream into Knots.

**No human reviews this fork.** The fork is assembled, audited and released
solely by an LLM (an automated coding agent): candidates are found, merged and
audited with no human involvement, and the release is cut automatically.

**Nor are the merged changes necessarily human-reviewed anywhere else.** Many of
the changes pulled into Vibe are themselves the unreviewed output of other LLMs,
and some may never have been seen by any human at all. Treat everything in this
release as unreviewed code.

The automated audit looks for malicious or obfuscated changes before a candidate
is merged, but it is best-effort and carries all the risks of unreviewed code. Do
not rely on it as a substitute for human review. Vibe intends not to expose
defects inherited from upstream Knots, but cannot guarantee their absence.

This release is based on Bitcoin Knots 29.5.1.knots20260508 and includes the
complete set of fixes from that release (including its policy and spam-filter
fixes), plus the Vibe-specific changes listed below.

<!-- TODO: fork download URL, issue tracker, and announcement list -->
Please report bugs using the issue tracker for this fork.

How to Upgrade
==============

If you are running an older version, shut it down. Wait until it has completely
shut down (which might take a few minutes in some cases), then run the
installer (on Windows) or just copy over `/Applications/Bitcoin Vibe Node`
(on macOS) or `bitcoind`/`bitcoin-qt` (on Linux).

Upgrading directly from very old versions of Bitcoin Core, Bitcoin Knots, or an
earlier Bitcoin Vibe Node release is possible, but it might take some time if
the data directory needs to be migrated. Old wallet versions are generally
supported.

Compatibility
=============

Bitcoin Vibe Node is supported on the same operating systems as the Bitcoin
Knots release it is based on: systems using the Linux kernel, macOS 13+, and
Windows 10+. It is not recommended to use Bitcoin Vibe Node on unsupported
systems.

Known Bugs
==========

See the Bitcoin Knots 29.5.1.knots20260508 release notes for known issues that
are inherited from the base release.

Notable changes
===============

This is the first Bitcoin Vibe Node release. On top of Bitcoin Knots
29.5.1.knots20260508, it adds:

Storage
-------

- Block and undo files are now created with the NOCOW (no copy-on-write)
  attribute on Btrfs, so the filesystem updates them in place instead of
  copying. This applies by default only on Btrfs; the new `-setnocow` option can
  force it on other filesystems that support NOCOW.

Networking
----------

- Pruned nodes (and nodes that have not yet downloaded some historical blocks)
  can now re-fetch block data they no longer have automatically from peers, on
  demand, so wallet rescans and historical-block RPC calls work without a full
  re-download. This is controlled by the new `-refetchblocks` option (default
  on). Requests made through the affected RPCs and wallet rescans may wait for
  a peer to serve the data. (vibe#4)

- A node now serves raw BLAKE2b-committed blocks to peers that hold download
  permission, and no longer requires a peer to advertise `NODE_WITNESS` as long
  as it advertises `NODE_BLAKE2B`. (knots#488, knots#517)

Relay policy and fees
---------------------

- The default `-minrelaytxfee`, `-incrementalrelayfee`, and `-blockmintxfee`
  have been lowered from 1 sat/vB to 0.1 sat/vB. (knots#528)

- Relay policy now counts output hashes and keys that are really data toward the
  `-datacarriersize` budget under the new default-on `-rejectfakeoutputs` rule
  (disable with `-rejectfakeoutputs=0`). (knots#389)

- TRUC (topologically restricted until confirmation, "v3") mempool restrictions
  are now enforced by default. (knots#447)

- Relay policy now classifies revealed input scripts by shape and refuses
  unknown shapes by default, and unproven script fields and unproven multisig
  keys are counted against the `-datacarriersize` budget. LND's taproot
  revocation leaf is now recognised and may relay within that budget.
  (knots#481, knots#487, knots#527)

- `-rejecttokens` now also recognises JSON-shaped and Omni-layer token
  messages. (knots#489)

RPC and mining
--------------

- A new `dumpsettings`/`setsettings` RPC pair can read and change the node's
  core policy settings at runtime; the same shared settings interface now backs
  the Qt options dialog. (knots#154)

- Transaction results in RPC, the wallet, the Qt transaction view, and
  `bitcoin-tx` now report a policy-aware virtual size. (knots#263)

- `getblocktemplate` no longer returns a `noncerange` field, and a miner may now
  request the Knots blake2b rule as an implicit replacement for the `segwit`
  rule. (knots#518, knots#519)

Wallet
------

- PSBTs can now carry the public extended keys their descriptor inputs derive
  from (`PSBT_GLOBAL_XPUB`), so a stateless signer can rebuild the scripts. This
  is filled in automatically where relevant, and can be requested explicitly by
  the new `include_xpubs` option on the PSBT RPCs. (vibe#3)

- When a PSBT contains `SIGHASH_SINGLE` inputs with no corresponding output,
  signing now skips those inputs instead of failing. (knots#493)

GUI
---

- The "Banned peers" list in the console window is now collapsible, and the Qt
  intro dialog preserves an existing chain's prune setting. (knots#401,
  knots#460)

Other
-----

- A warning is now logged when a `bitcoin.conf` found in a default data
  directory is silently ignored. (knots#286)

- When the chain is stuck on a block that was previously marked invalid, the
  node re-validates it and warns how to proceed. (knots#431)

- The node now stops with an error if it detects UTXO database deserialization
  errors, instead of continuing. (knots#494)

### Storage

- vibe#1 fs: Add optional NOCOW support for block and undo files

### Policy and spam filters

- knots#389 policy: Count output hashes and keys that are really data toward the datacarrier limit (-rejectfakeoutputs, default on)
- knots#447 policy: Enforce TRUC restrictions by default
- knots#481 policy: Refuse unknown revealed input script shapes by default; count unproven script fields toward -datacarriersize
- knots#487 policy: Relay LND's taproot revocation leaf within -datacarriersize
- knots#489 policy: Add JSON and Omni token messages to -rejecttokens
- knots#525 policy: Read BPUB multisigs with any opcodes after them
- knots#527 policy: Count unproven multisig keys across a transaction
- knots#528 policy: Lower default -minrelaytxfee, -incrementalrelayfee and -blockmintxfee to 0.1 sat/vB

### Net

- knots#452 net_processing: Reject sendcmpct announce values greater than 1
- knots#488 net: Serve BLAKE2b blocks to peers with download permission
- knots#517 net: Don't require NODE_WITNESS of peers advertising NODE_BLAKE2B
- knots#522 torcontrol: Warn when an established Tor control connection is lost
- knots#523 Bugfix: torcontrol: Clear reply handlers and message when disconnecting
- vibe#4 net: Add automatic/on-demand block re-fetching on pruned nodes

### RPC

- knots#154 rpc: Add dumpsettings/setsettings and a shared core policy settings interface
- knots#263 rpc: Report policy-aware virtual size in RPC, wallet and GUI transaction results
- knots#518 RPC/mining: Drop noncerange from getblocktemplate
- knots#519 RPC/mining: Accept the blake2b getblocktemplate rule in place of segwit

### Wallet

- knots#493 wallet: Skip signing SIGHASH_SINGLE PSBT inputs with no corresponding output
- knots#500 wallet: fix malleated transaction metadata sync (backport of bitcoin/bitcoin#35975)
- knots#505 wallet: restore replaced_by_txid on malleations of wallets from older versions
- vibe#3 wallet: Populate PSBT_GLOBAL_XPUB from descriptor origins

### GUI

- knots#401 gui: Make the "Banned peers" list collapsible
- knots#460 qt: Keep an existing chain's prune setting in the intro dialog
- knots#524 GUI/paymentserver: Cleanup broken IPC connections

### Build

- knots#237 build: Propagate hardening flags to the bundled libraries and the depends build
- knots#254 build: Extract hardening flags into a reusable CMake module

### Tests

- knots#392 test: Extend header-v2 test vectors and strengthen block-header fuzz invariants
- knots#512 test: Add BLAKE2b-256 test vectors across internal block boundaries

### Misc

- knots#286 config: Warn when a bitcoin.conf in a default data directory is ignored
- knots#291 kernel: Refresh mainnet assumevalid, chainTxData, headerssync and assumeutxo parameters
- knots#431 validation: Re-validate a block marked invalid that is holding the chain back and warn how to proceed
- knots#482 chainparams: Add a regtest-only historical coinbase maturity option
- knots#494 db: Abort on UTXO deserialization errors
- knots#495 log: Escape newlines in log messages
- knots#511 crypto: Make blake2b_init_param static and propagate BLAKE2b update/final errors

Credits
=======

Thanks to everyone who directly contributed code to this release:

- 2rdzy
- Ava Chow
- Bortlesboat
- Chris Guida
- connorslab
- Copilot
- furszy
- Hennadii Stepanov
- Jason Sopko
- jeanpablo
- Kilombino
- Kyle Santiago
- Lőrinc
- Luke Dashjr
- MarcoFalke
- Robert Clarke

These are the authors of the code newly added by this fork; they did not review
this release. The fork is assembled and audited automatically by an LLM (see
above), and some of the added changes were themselves generated by LLMs.
