# Universe vendor SDKs

This repository defines the SDK packages consumed by the trading and market-data
adapters. Universe links the stable targets in `sdk_catalog.json`. The catalog
records each bundle's active release, vendor package version or content-based
identifier, integration platform, and SHA-256 of every package file.

Place SDK payloads in the directories recorded in `sdk_catalog.json`. An SDK
payload checkout mounted separately can be selected with `TRADE_API_SDK_ROOT`.
Use the vendor's designated distribution channel to obtain packages. Only
distribute packages to an audience covered by their redistribution terms.
Store account, site and endpoint configuration separately from SDK payloads.

```sh
python3 tools/sdk_catalog.py list
python3 tools/sdk_catalog.py verify
python3 tools/sdk_catalog.py verify --bundle yd --release 1.486.96.84
```

## Update a version

1. Record the vendor package version, acquisition source, platform and SDK
   files. When a vendor supplies no version, use a distinct identifier based
   on the recorded payload hash. Record component versions separately when
   a package contains artifacts labeled with different versions.
2. Unpack the new release in its own directory. Run
   `python3 tools/sdk_catalog.py scan --payload-directory <relative-package-dir>`
   and add the generated file manifest and target mappings under `releases`.
   Keep the previous release available for reproducible builds.
3. Build the affected adapters against the candidate. Select a cataloged
   release temporarily with `-DTRADE_API_<BUNDLE>_RELEASE=<release>`, using the
   uppercase bundle name. Run the common acceptance standard for each trading
   gateway or market-data source affected by the SDK change.
4. Change `active` after acceptance. Commit the catalog and record the tested
   SDK repository revision with the Universe build and acceptance evidence.
   Rebuild against the prior recorded revision and package when rolling back.

The top-level vendor directories contain the payload layouts. `cmake/` defines
the linking contract, and `tools/` contains the catalog inspection and
verification command.
