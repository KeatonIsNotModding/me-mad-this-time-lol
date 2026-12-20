# KMS Remover (.so Build for Codespaces)

## Build
```bash
chmod +x build.sh
./build.sh
```

Output: `build/libkms_remover.so`

## Exported C Functions
- `int kms_scrub_buffer(uint8_t* data, size_t data_len, const char* keywords_newline_delimited, uint8_t fill_byte, int case_insensitive)`
- `const char* kms_remover_version()`
