Bitcoin Vibe Node version 29.5.1.knots20260508.vibe20261208 is now available.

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

- When the compact-block reconstruction extra pool is in use (under
  `-rejecttokens`), it can now be persisted across restarts with the new
  `-persistextrapool` option (off by default), avoiding a slow re-request of its
  transactions from peers after a restart. (knots#313)

- A low-disk-space startup now prunes *less* during initialization, never
  further than the configured `-prune` target would. (knots#158)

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

- Once the tip is past the shared pre-fork history, peers that do not advertise
  `NODE_BLAKE2B` are disconnected, except manually-added, `noban`, address-fetch
  and feeler connections. (knots#412)

- A node no longer begins header sync with a pre-fork peer while a fork-aware
  (`NODE_BLAKE2B`-advertising) peer is connected; if no fork-aware peer is
  connected, it still syncs headers from whichever peers it has. (knots#418)

- A node configured `-onlynet=onion` without a usable onion proxy now logs a
  one-time warning telling the operator to set `-proxy`/`-onion`. (knots#529)

- If an authenticated Tor control connection is lost, the node logs a warning
  that the onion service is no longer advertised until Tor reconnects, and —
  when the onion proxy came from Tor itself — that outbound onion connections
  through it may fail. (knots#522)

Relay policy and fees
---------------------

- The default `-minrelaytxfee`, `-incrementalrelayfee`, and `-blockmintxfee`
  have been lowered from 1 sat/vB to 0.1 sat/vB. (knots#528)

- Relay policy now counts output hashes and keys that are really data toward the
  `-datacarriersize` budget under the new default-on `-rejectfakeoutputs` rule
  (disable with `-rejectfakeoutputs=0`). (knots#389)

- TRUC (topologically restricted until confirmation, "v3") mempool restrictions
  are now enforced by default. (knots#447)

- Relay policy now classifies revealed input scripts by shape. The new
  `-rejectunknowninputscripts` option (off by default) refuses unknown shapes
  and counts unproven script fields past `-unprovenfieldallowance`, together
  with unproven multisig keys, against the `-datacarriersize` budget. Off, no
  script is refused and nothing is counted. LND's taproot revocation leaf, and the
  swap and HTLC layouts seen on mainnet, are among the recognised shapes.
  (knots#481, knots#487, knots#527)

- `-rejecttokens` now also recognises JSON-shaped and Omni-layer token
  messages. (knots#489)

- The new `-rejectnetnegativeinputs` option (off by default) refuses a
  transaction whose input would cost more to spend, at the transaction's
  feerate, than the input is worth; key-path spends are always allowed.
  (knots#271)

- The new default-on `-coinblocksvsizediscount` gives older, higher-"coinblocks"
  coins a lower effective policy vsize, so long-unspent coins clear the feerate
  floor more easily; it is forced off under `-corepolicy`. (knots#280)

- The block-assembly minimum fee again rises with block fullness, past
  `-blockmintxfeerampstart` percent full (default 50), as in Satoshi's original
  rule. (knots#338)

- The new `-scriptsigcost` policy setting (default `1.0`, a no-op) reprices
  non-witness `scriptSig` bytes for policy purposes; data bytes are still
  charged at least `-datacarriercost`. (knots#343)

- `-mempoolreplacement` gains a `feerate` mode, requiring only that a
  replacement cover its own relay bandwidth instead of the absolute-fee bump.
  (knots#275)

Memory
------

- The memory-pressure path has been reworked so caches are flushed before the
  node is OOM-killed, and `-lowmem` now defaults on at a 256 MiB threshold.
  (knots#261, knots#279)

Validation
----------

- While a UTXO snapshot is active, the background chainstate revalidates history
  one block at a time instead of in 32-block bursts, and yields between blocks
  while an RPC call is in flight, so RPCs that need the validation lock no longer
  stall behind long stretches of background revalidation. (vibe#6)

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

- `getgeneralinfo` gains an `expiry` field reporting when the node software will
  expire. (knots#247)

- A `-blocknotify` command beginning with `http://` is now delivered over a
  native HTTP path instead of forking a shell, removing the fork/exec latency
  before a miner is told of a new tip. (knots#307)

- A new `scriptthreadsinfo` RPC reports the script-verification throughput
  calibrated at startup. (knots#278)

- New read-only `getminerrevenue` and `getcoinbasepayouts` RPCs summarise how
  miners were paid over recent blocks (subsidy vs fees, claimed and unclaimed
  reward, per-block fee share) and how coinbase outputs were distributed across
  payout scripts. `getminerrevenue` reads undo data, so the blocks it analyses
  must be unpruned. (knots#415, knots#417)

- The compact-block reconstruction extra-tx cache is now populated only once the
  node has been asked to mine (`getblocktemplate`); a new read-only
  `getextratxinfo` RPC reports whether it is enabled. (knots#200)

- Block assembly's coin-age priority selection no longer picks transactions that
  carry ephemeral dust on their own, since it cannot guarantee the dust is spent
  in the same block; such transactions are left to fee-based package selection
  instead. (knots#439)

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

- The Debug window's network traffic graph is reworked, with selectable time
  ranges and sample history persisted across sessions. (knots#104)

- The RPC console's wallet selector can follow the main window's displayed
  wallet instead of silently running against a different one. (knots#331)

- The Options dialog's SOCKS/Tor proxy fields now validate their input, and the
  collapsible option groups no longer flicker while laying out. (knots#182,
  knots#281)

- The status bar is now laid out in two rows, with the sync progress display
  centred and the sync-status text and block/connection icons on the first row.
  (knots#194)

- A new Theme preference in the Display options switches the interface between
  the system appearance and a light or dark theme, applied through a
  Fusion-based palette; the GUI's warning and error colors now follow the theme
  instead of being hard-coded. (knots#283)

Android
-------

- A native Android (arm64) build is now produced entirely from source: the Qt
  GUI is packaged as an APK / Android App Bundle (with detached-signing support),
  and the node is also available as an embeddable C/JNI module. The build uses a
  source-built AOSP/LLVM toolchain, Qt 6.12, D8 and AAPT2, with no Gradle and no
  prebuilt AndroidX, JDK, or Soong binaries. (vibe#5)

Build
-----

- New off-by-default `WITH_JEMALLOC` and `WITH_YYJSON` build options; the CMake
  build can also install a zsh completion file for `bitcoin-cli`. (knots#315,
  knots#326, knots#199)

- `contrib/verify-binaries` now verifies Bitcoin Knots releases, and the Guix
  builder gained Docker output hosts. (knots#408, knots#236)

Other
-----

- A warning is now logged when a `bitcoin.conf` found in a default data
  directory is silently ignored. (knots#286)

- When the chain is stuck on a block that was previously marked invalid, the
  node re-validates it and warns how to proceed. (knots#431)

- A new spending-policy layer and its `compile_tr()` descriptor function
  compile a miniscript policy directly to a Huffman-weighted TapTree.
  (knots#270)

- A standalone `contrib/txbridge` tool can relay transactions from
  SHA256d-network peers into a local node. (knots#393)

- The tree briefly carried the design notes and identity of **ZBTC**, a
  stranger's proposed new coin (12 documents, a README rewrite, a dormant ASERT
  target helper and a dormant `zbtc-core/` C skeleton). That has been taken back
  out: none of it was consensus-active here, and Vibe stages Bitcoin changes.
  Three defects that rode along are kept: `contrib/circular-dependencies.py`
  never stripped `.c`/`.cpp` from module names because of an unreachable
  `return`, hiding every cycle through a translation unit; the CI runner
  selection read outputs the job never declared; and the workflow concurrency
  group was unique per run, so `cancel-in-progress` never fired. (knots#533, vibe#9)

- The node now stops with an error if it detects UTXO database deserialization
  errors, instead of continuing. (knots#494)

### Storage

- vibe#1 fs: Add optional NOCOW support for block and undo files
- knots#313 node: Persist the compact-block extra pool with -persistextrapool
- knots#158 blockstorage: Prune less during init when disk space is low

### Policy and spam filters

- knots#389 policy: Count output hashes and keys that are really data toward the datacarrier limit (-rejectfakeoutputs, default on)
- knots#447 policy: Enforce TRUC restrictions by default
- knots#481 policy: Classify revealed input script shapes; add -rejectunknowninputscripts (off by default) and count unproven script fields toward -datacarriersize
- knots#487 policy: Relay LND's taproot revocation leaf within -datacarriersize
- knots#489 policy: Add JSON and Omni token messages to -rejecttokens
- knots#525 policy: Read BPUB multisigs with any opcodes after them
- knots#527 policy: Count unproven multisig keys across a transaction
- knots#528 policy: Lower default -minrelaytxfee, -incrementalrelayfee and -blockmintxfee to 0.1 sat/vB
- knots#271 policy: Add -rejectnetnegativeinputs (reject inputs costing more than they are worth)
- knots#280 policy: Add -coinblocksvsizediscount (default on; vsize discount for older coins)
- knots#338 policy: Restore the size-dependent block minimum fee (-blockmintxfeerampstart)
- knots#343 policy: Add -scriptsigcost to reprice non-witness scriptSig bytes
- knots#275 policy: Add a feerate mode to -mempoolreplacement

### Net

- knots#452 net_processing: Reject sendcmpct announce values greater than 1
- knots#488 net: Serve BLAKE2b blocks to peers with download permission
- knots#517 net: Don't require NODE_WITNESS of peers advertising NODE_BLAKE2B
- knots#522 torcontrol: Warn when an established Tor control connection is lost
- knots#523 Bugfix: torcontrol: Clear reply handlers and message when disconnecting
- knots#412 net: Disconnect peers lacking NODE_BLAKE2B past the fork height
- knots#418 net: Never start header sync with a pre-fork peer while a fork-aware peer is connected
- knots#200 net: Enable the compact-block extra-tx cache only once the node is mining
- knots#529 torcontrol: Warn when -onlynet=onion has no onion proxy
- vibe#4 net: Add automatic/on-demand block re-fetching on pruned nodes

### RPC

- knots#154 rpc: Add dumpsettings/setsettings and a shared core policy settings interface
- knots#263 rpc: Report policy-aware virtual size in RPC, wallet and GUI transaction results
- knots#518 RPC/mining: Drop noncerange from getblocktemplate
- knots#519 RPC/mining: Accept the blake2b getblocktemplate rule in place of segwit
- knots#247 rpc: Add getgeneralinfo expiry field
- knots#307 rpc: Deliver http:// -blocknotify commands without forking a shell
- knots#278 rpc: Add scriptthreadsinfo (startup script-verification calibration)
- knots#415 rpc: Add getminerrevenue (subsidy vs fees over recent blocks)
- knots#417 rpc: Add getcoinbasepayouts (coinbase payout distribution)
- knots#200 rpc: Add getextratxinfo (compact-block extra-tx cache status)

### Wallet

- knots#493 wallet: Skip signing SIGHASH_SINGLE PSBT inputs with no corresponding output
- knots#500 wallet: fix malleated transaction metadata sync (backport of bitcoin/bitcoin#35975)
- knots#505 wallet: restore replaced_by_txid on malleations of wallets from older versions
- vibe#3 wallet: Populate PSBT_GLOBAL_XPUB from descriptor origins

### GUI

- knots#401 gui: Make the "Banned peers" list collapsible
- knots#460 qt: Keep an existing chain's prune setting in the intro dialog
- knots#524 GUI/paymentserver: Cleanup broken IPC connections
- knots#104 qt: Rework the network traffic graph (ranges + session persistence)
- knots#331 qt: Fix the RPC console wallet selector (follow the displayed wallet)
- knots#182 qt: Validate the Options dialog SOCKS/Tor proxy fields
- knots#281 qt: Rework collapsible option groups (no relayout flicker)
- knots#194 qt: Two-row status bar with a centred progress display
- knots#283 qt: Add a Fusion-based System/Light/Dark theme selector
- vibe#5 android: Add a native Android (arm64) GUI application target

### Build

- knots#237 build: Propagate hardening flags to the bundled libraries and the depends build
- knots#254 build: Extract hardening flags into a reusable CMake module
- knots#199 build: Generate and install a zsh completion file for bitcoin-cli
- knots#326 build: Add an off-by-default WITH_YYJSON UniValue backend
- knots#315 build: Add an off-by-default WITH_JEMALLOC option
- knots#236 guix: Add Docker output hosts
- knots#408 contrib: Retarget verify-binaries to Bitcoin Knots
- knots#530 ci: Pin test-each-commit to the ubuntu-24.04 image
- knots#224 build: Split the Coverage genhtml HTML_OPTS from LCOV_OPTS
- vibe#5 guix: Build a source-only Android (arm64) distribution (AOSP/LLVM toolchains, Qt 6.12, D8, AAPT2, signing tools), without Gradle or prebuilt AndroidX/JDK binaries
- vibe#5 android: Package the Qt app as an APK / Android App Bundle with deterministic archives and detached APK/AAB signing and verification
- vibe#5 android: Expose the node as an embeddable C and JNI module

### Tests

- knots#392 test: Extend header-v2 test vectors and strengthen block-header fuzz invariants
- knots#512 test: Add BLAKE2b-256 test vectors across internal block boundaries
- knots#232 test: Add mapport (PCP/UPnP) unit-test hooks and tests
- knots#347 univalue: Canonicalize \uXXXX escapes in the round-trip test
- knots#209 test: Strengthen the feature_block invalid-header-version case
- knots#367 contrib: Make verify-commits fail closed on unreconcilable history
- vibe#9 ci: Declare the runner-selection outputs the workflow reads
- vibe#9 ci: Cancel superseded runs on the same branch
- vibe#9 contrib: Fix an unreachable return that left `.c`/`.cpp` module names unstripped in circular-dependencies.py
- vibe#9 test: Record the cycles the repaired circular-dependencies checker finds

### Misc

- knots#286 config: Warn when a bitcoin.conf in a default data directory is ignored
- knots#291 kernel: Refresh mainnet assumevalid, chainTxData, headerssync and assumeutxo parameters
- knots#431 validation: Re-validate a block marked invalid that is holding the chain back and warn how to proceed
- knots#482 chainparams: Add a regtest-only historical coinbase maturity option
- knots#494 db: Abort on UTXO deserialization errors
- knots#495 log: Escape newlines in log messages
- knots#511 crypto: Make blake2b_init_param static and propagate BLAKE2b update/final errors
- knots#270 script: Add a spending-policy layer and the compile_tr() descriptor function
- knots#342 mining: Use real consensus weight in BlockAssembler::TestPackage
- knots#393 contrib: Add the txbridge transaction-relay tool
- knots#96 doc: Point the build guides at Bitcoin Knots repositories
- knots#233 doc: Rename Bitcoin Core to Bitcoin Knots in the JSON-RPC interface doc
- knots#248 doc: Clarify the data scope of ZMQ notifications
- knots#240 validation: Minor LoadChainTip cleanup
- knots#314 doc: Update CONTRIBUTING.md for Bitcoin Knots
- knots#251 script: Default-initialise KeyOriginInfo::fingerprint
- knots#88 contrib/signet: Allow --max-interval below 960
- knots#439 policy: Skip ephemeral-dust transactions in coin-age priority selection
- vibe#6 validation: Connect one block per step on the background chainstate

Credits
=======

Thanks to everyone who directly contributed code to this release:

- 2rdzy
- 8144225309
- Ataraxia
- Ava Chow
- bigshiny90
- Bortlesboat
- btc4547
- cal-gooo
- Chris Guida
- connorslab
- furszy
- Garland Key
- Hennadii Stepanov
- Jason Sopko
- jeanpablo
- Kilombino
- Kyle Santiago
- Léo Haf
- lucas-naman
- Lionel Wardhaugh
- Lőrinc
- Luke Dashjr
- Marcel Hernandez
- Marcel Stampfer
- MarcoFalke
- Philip D'Ath
- R E Broadley
- Robert Clarke
- Steven M

These are the authors of the code newly added by this fork; they did not review
this release. The fork is assembled and audited automatically by an LLM (see
above), and some of the added changes were themselves generated by LLMs.
