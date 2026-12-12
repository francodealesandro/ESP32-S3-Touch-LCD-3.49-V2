# Qué hay publicado y de dónde sale

La placa muestra la versión y el id de compilación en **Ajustes > Acerca de**, al arrancar y en `/status` (`fw` y `build`). Tiene que
coincidir con esta tabla y con el manifiesto (`base/manifest.json`: `version` y `build`).

| Versión (id que muestra la placa) | Commit del código | sha256 de phosphor.bin | Estado |
|---|---|---|---|
| **v1.0.2 (098dd9a)** | `098dd9ae6fc3b762b5fbc14bfbebb77a8cbeb9e7` | `6544d1404e496ecf0b3d8e40911d05fd04ecc234325d82876d71a98729319161` | publicada (carpeta `base/v1.0.2/`) |
| v1.0.0 | varios | — | **retirada**: hubo varias compilaciones con ese mismo número (por eso se versionó); ya no se sirve, queda en git |
| phosphor v2.0.3 (original) | melihkoray/phosphor v2.0.3 | `c7af9c272d34ed8d867f4389055af5a9afc53471a4559d36d12b8d60b5859aa0` | publicada (carpeta `original/v2.0.3/`), sin modificar |

## Custom v1.0.2 (098dd9a) (carpeta `base/`)

Compilado del commit `098dd9ae6fc3b762b5fbc14bfbebb77a8cbeb9e7` de este proyecto (basado en phosphor v2.0.3). sha256 de cada parte:
    e17044d825b13752add2a50665e30f4b9810c4609f75f4cb8e26cd2e62d44490  assets.bin
    f94c5d786a7a8fab06ac5d10e33bf37711a6697636dc037559ea19cc410a17f0  boot_app0.bin
    84bb365666003b051f564d04380d0cf5d9d85c420ddafe9fc863071b49e49bfc  bootloader.bin
    e061a8d623fa6d94c12b72bebe90a81c7d7469a8c2c10bb1f480c96531d5dbdb  partitions.bin
    6544d1404e496ecf0b3d8e40911d05fd04ecc234325d82876d71a98729319161  phosphor.bin

## Original v2.0.3

Release oficial de https://github.com/melihkoray/phosphor/releases/tag/v2.0.3, sin modificar. Verificado con su `SHA256SUMS.txt` y con
`gh attestation verify <archivo> -R melihkoray/phosphor` (terminó con código 0). sha256 de cada parte:
    1c468593bacde4b50524c1b9acf01115c2deec3b549bcba9d47db79d6536e07b  assets.bin
    f94c5d786a7a8fab06ac5d10e33bf37711a6697636dc037559ea19cc410a17f0  boot_app0.bin
    84bb365666003b051f564d04380d0cf5d9d85c420ddafe9fc863071b49e49bfc  bootloader.bin
    e061a8d623fa6d94c12b72bebe90a81c7d7469a8c2c10bb1f480c96531d5dbdb  partitions.bin
    c7af9c272d34ed8d867f4389055af5a9afc53471a4559d36d12b8d60b5859aa0  phosphor.bin

phosphor es de Melih Koray, licencia GPL-3.0. El código fuente está en https://github.com/francodealesandro/ESP32-S3-Touch-LCD-3.49-V2
