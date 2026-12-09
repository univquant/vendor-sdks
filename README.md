# Vendor SDKs

This repository defines the SDK packages consumed by the trading and market-data
adapters. The adapters link the stable targets in `sdk_catalog.json`. The catalog
records each bundle's active release, vendor package version or content-based
identifier, integration platform, and SHA-256 of every package file.

Place SDK payloads in the directories recorded in `sdk_catalog.json`. An SDK
payload checkout mounted separately can be selected with `VENDOR_SDK_ROOT`.
Use the vendor's designated distribution channel to obtain packages. Only
distribute packages to an audience covered by their redistribution terms.
Store account, site and endpoint configuration separately from SDK payloads.
Project members can use the separately versioned package mirror as their SDK
root. [Private SDK package mirror](https://github.com/univquant/vendor-sdks-payloads).

```sh
python3 tools/sdk_catalog.py list
python3 tools/sdk_catalog.py verify
python3 tools/sdk_catalog.py verify --bundle yd --release 1.486.96.84
```

Building an adapter verifies the cataloged inputs for its SDK CMake target.
An input failure reports the filename and stops the build. Each successful
check writes a JSON record in `sdk-inputs/` under the SDK build directory.
Save the record with acceptance evidence. It includes the selected release,
catalog digest, and each file checked. Use `verify` for the complete bundle,
including packages for other platforms and auxiliary files.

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
   release temporarily with `-DVENDOR_SDK_<BUNDLE>_RELEASE=<release>`, using the
   uppercase bundle name. Run the common acceptance standard for each trading
   gateway or market-data source affected by the SDK change.
4. Change `active` after acceptance. Commit the catalog and record the tested
   SDK repository revision with the adapter build and acceptance evidence.
   Rebuild against the prior recorded revision and package when rolling back.

The top-level vendor directories contain the payload layouts. `cmake/` defines
the linking contract, and `tools/` contains the catalog inspection and
verification command.
