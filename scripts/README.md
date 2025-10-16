## Various Scripts

### 1. Generating SBOM

- `generate-sbom.sh`: The script generates SBOM using `syft+grype`. I assume they are installed.

```bash
# Generate the SBOM (and optional scan):

scripts/generate-sbom.sh            # uses build/debug/secure_warning_demo
scripts/generate-sbom.sh build/relwithdebinfo/secure_warning_demo  # alternate binary
```
