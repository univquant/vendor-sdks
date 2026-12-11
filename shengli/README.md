# Shengli REM stock-option SDK

This Linux x86-64 package preserves the stock-option API payload from the
historical integration snapshot. Its trading library reports version
`1.3.8.19038`. The quote library has no public version symbol, so its catalog
identifier uses its SHA-256 prefix. The file manifest records the original
headers, trading and quote libraries, and both private trading dependencies.

```sh
python3 tools/sdk_catalog.py verify --bundle shengli_stock
```

Use the broker's API distribution and release documentation to confirm
compatibility with the intended venue environment.
