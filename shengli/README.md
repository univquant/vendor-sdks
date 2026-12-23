# Shengli REM for Linux x86-64

Select the active `shengli_stock` bundle through the SDK catalog.

| Component | Release | Source |
| --- | --- | --- |
| Trading | 1.3.243.13003 | Vendor option API, 2026-07-30. The runtime library is named `libRemStockTradeApi_1.8.so`. |
| OpenSSL compatibility | 1.0.2o-4.el8_10.4 | Rocky Linux 8 [compat-openssl10](https://dl.rockylinux.org/pub/rocky/8/AppStream/x86_64/os/Packages/c/compat-openssl10-1.0.2o-4.el8_10.4.x86_64.rpm). See the included OpenSSL license. |

The `1.3.243.13003` delivery is trading-only and ships no quote library; do not
bundle the incompatible legacy `libRemStockQuoteApi.so` (`ec2214665bbd`, 280-byte
depth struct vs. live 288-byte EQS frames with `TradingPhaseCode[8]`) into it.
Solar's `ShengliSnapshotSource` speaks the Shengli EQS TCP wire protocol
natively without a vendor quote `.so`.

The native trading SDK needs both `libssl.so.10` and `libcrypto.so.10`. Stage the
matched pair in the adapter's local library directory. Leave system libraries
unchanged. This product includes software developed by the OpenSSL Project
for use in the OpenSSL Toolkit. This product includes cryptographic software
written by Eric Young (eay@cryptsoft.com).

The upstream trading archive SHA-256 is
`78b7dc6f8e72536818bcb53a63525ec6db6f9ac693abfc20b36b06d262d522be`.
The compatibility RPM SHA-256 is
`17e9629a1d6a6bd0d56b1946640b41e5f61692755ba59b1495f5bae6a831eb6`.
The catalog records each installed file's digest. Validate the checkout with
`python3 tools/sdk_catalog.py verify --bundle shengli_stock`.

## Vendor documentation for 1.3.243.13003

- [期权交易接入规则 1.8](docs/1.3.243.13003/access-guide-1.8.doc) and [配套流程图](docs/1.3.243.13003/access-guide-1.8.vsd)
- [241 版本接口变更](docs/1.3.243.13003/interface-changes-241.doc)
- [裸协议报单](docs/1.3.243.13003/raw-orders.pdf) and [UDP 报单](docs/1.3.243.13003/udp-orders.pdf)
- [上交所期权测试错误码 CV3.3](docs/1.3.243.13003/sse-option-errors-cv3.3-test.xlsx)

The trading headers shipped with this release define the ABI. The older raw
order examples omit the third transport argument of `SendRawData`. Select
`PROTO_TYPE_TCP` or `PROTO_TYPE_UDP` explicitly. Use the current address
structure's `UdpTradePort` when configuring the SDK's UDP connection.
