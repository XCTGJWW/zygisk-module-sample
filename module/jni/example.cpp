name: Build Zygisk Module
on:
  push:
    branches: [ main ]
  workflow_dispatch:

jobs:
  build:
    runs-on: ubuntu-latest
    steps:
      - name: Checkout
        uses: actions/checkout@v4
        with:
          submodules: recursive

      - name: Setup NDK
        uses: nttld/setup-ndk@v1
        with:
          ndk-version: r27c

      - name: Build
        run: |
          cd module
          ndk-build

      - name: Upload zip
        uses: actions/upload-artifact@v4
        with:
          name: zygisk-module
          path: module/dist/
