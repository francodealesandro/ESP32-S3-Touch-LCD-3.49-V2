# Origen de los binarios

- **Custom (v1.0.0), carpeta base/:** compilada del commit `6a5da15a6750cacf7416aa4aa8fc96d7ae5873f4` de este proyecto (copia privada de phosphor con los cambios de regalo-donato).
  sha256:
  bfb20d661474c0b31ef9785ef1389c3868804c541d254320a6358d0c3ea39b2c  assets.bin
  f94c5d786a7a8fab06ac5d10e33bf37711a6697636dc037559ea19cc410a17f0  boot_app0.bin
  84bb365666003b051f564d04380d0cf5d9d85c420ddafe9fc863071b49e49bfc  bootloader.bin
  e061a8d623fa6d94c12b72bebe90a81c7d7469a8c2c10bb1f480c96531d5dbdb  partitions.bin
  fc004d57a5fbc01acb3b605f79783b25930a06084a530835b66eabebe6c7ee7b  phosphor.bin
- **original (v2.0.3):** release oficial de https://github.com/melihkoray/phosphor/releases/tag/v2.0.3, sin modificar.
  Verificado con su `SHA256SUMS.txt` y con `gh attestation verify <archivo> -R melihkoray/phosphor` (salió bien).
  sha256:
  1c468593bacde4b50524c1b9acf01115c2deec3b549bcba9d47db79d6536e07b  assets.bin
  f94c5d786a7a8fab06ac5d10e33bf37711a6697636dc037559ea19cc410a17f0  boot_app0.bin
  84bb365666003b051f564d04380d0cf5d9d85c420ddafe9fc863071b49e49bfc  bootloader.bin
  e061a8d623fa6d94c12b72bebe90a81c7d7469a8c2c10bb1f480c96531d5dbdb  partitions.bin
  c7af9c272d34ed8d867f4389055af5a9afc53471a4559d36d12b8d60b5859aa0  phosphor.bin

phosphor es de Melih Koray, licencia GPL-3.0. Quien recibe estos binarios puede pedir el código fuente (pedíselo a Franco).
