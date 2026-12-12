# Qué hay publicado y de dónde sale

La placa muestra la versión y el id de compilación en **Ajustes > Acerca de**, al arrancar y en `/status` (`fw` y `build`). Tiene que
coincidir con esta tabla y con el manifiesto (`base/manifest.json`: `version` y `build`).

| Versión (id que muestra la placa) | Commit del código | sha256 de phosphor.bin | Estado |
|---|---|---|---|
| **v1.0.4 (a8200b3)** | `a8200b3f70ec33da57d57c31782779e91ddec246` | `733d1917a330c7948662a61ef25c670d3af96a38484510a433ee2d6cc37c1e57` | lista para revisión de Jarvis; aún no publicada (carpeta `base/v1.0.4/`) |
| v1.0.3 (7b53f18) | `7b53f187093153a80f46ba6a61a140901aa3b7ec` | `bf2abadc99be0587c8f3aec7ced1ad111368911465f22d367b25617704aad4d3` | publicada; archivada en `docs/releases/v1.0.3/`, fuera de este sitio candidato |
| v1.0.2 (1e39fb8) | `1e39fb8f761664349c1d872c855c773899750441` | `176de1c028540e68aa5c8d664c28bbf45c2aa47ed3baa83a7a90626fd96d69ec` | **retirada**: bucle de reinicios al arrancar; archivada en `docs/releases-retired/v1.0.2/`, no se sirve |
| v1.0.0 | varios | — | **retirada**: hubo varias compilaciones con ese mismo número (por eso se versionó); ya no se sirve, queda en git |
| phosphor v2.0.3 (original) | melihkoray/phosphor v2.0.3 | `c7af9c272d34ed8d867f4389055af5a9afc53471a4559d36d12b8d60b5859aa0` | publicada (carpeta `original/v2.0.3/`), sin modificar |

## Custom v1.0.4 (a8200b3) (carpeta `base/`)

Compilado del commit `a8200b3f70ec33da57d57c31782779e91ddec246` de este proyecto (basado en phosphor v2.0.3). sha256 de cada parte:
    5d7b030c223c31459c5f34dc18f1d2f8c6b88b223ad69af0ae69fc835220b889  assets.bin
    f94c5d786a7a8fab06ac5d10e33bf37711a6697636dc037559ea19cc410a17f0  boot_app0.bin
    84bb365666003b051f564d04380d0cf5d9d85c420ddafe9fc863071b49e49bfc  bootloader.bin
    e061a8d623fa6d94c12b72bebe90a81c7d7469a8c2c10bb1f480c96531d5dbdb  partitions.bin
    733d1917a330c7948662a61ef25c670d3af96a38484510a433ee2d6cc37c1e57  phosphor.bin

## Original v2.0.3

Release oficial de https://github.com/melihkoray/phosphor/releases/tag/v2.0.3, sin modificar. Verificado con su `SHA256SUMS.txt` y con
`gh attestation verify <archivo> -R melihkoray/phosphor` (terminó con código 0). sha256 de cada parte:
    1c468593bacde4b50524c1b9acf01115c2deec3b549bcba9d47db79d6536e07b  assets.bin
    f94c5d786a7a8fab06ac5d10e33bf37711a6697636dc037559ea19cc410a17f0  boot_app0.bin
    84bb365666003b051f564d04380d0cf5d9d85c420ddafe9fc863071b49e49bfc  bootloader.bin
    e061a8d623fa6d94c12b72bebe90a81c7d7469a8c2c10bb1f480c96531d5dbdb  partitions.bin
    c7af9c272d34ed8d867f4389055af5a9afc53471a4559d36d12b8d60b5859aa0  phosphor.bin

phosphor es de Melih Koray, licencia GPL-3.0. El código fuente está en https://github.com/francodealesandro/ESP32-S3-Touch-LCD-3.49-V2
