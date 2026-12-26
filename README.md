# YAMUZI KERNEL-A12s — Galaxy A12s (SM-A127F) / Exynos 850 / ACK 7.3

Port do kernel Samsung Galaxy A12s (SM-A127F, Exynos 850 / S5E3830) para a base **Android Common Kernel (ACK) 7.3** (`android18-7.3`).

> **Status:** portagem de base concluída (importação + adaptações de API/DT/config). **Build de `Image.gz` não concluído/validado neste ambiente** e **sem teste em hardware**. Não presumir boot funcional.

## Base

- **Upstream:** https://android.googlesource.com/kernel/common
- **Branch base:** `android18-7.3` (ACK 7.3)
- **Branch deste repo:** `port/android18-7.3`
- **Fonte de bringup A12s (6.12):** https://github.com/SaneHyuke/android_kernel_samsung_a12s-6.12 (branch `stabilize/6.12.120-firstboot`)

## O que foi portado

- Device Tree A12s: `arch/arm64/boot/dts/exynos/exynos850-a12s.dts`, `exynos850-a12s-pending.dtsi`, overlays DTBO (`a12s_eur_open_w00_r00/r01`).
- Configuração: `arch/arm64/configs/exynos850_a12s_defconfig` (opções ACK/GKI mergeadas: Binder, SELinux, cgroup v2, eBPF/BTF, firmware loader, etc.).
- Scripts de build/empacotamento: `build_kernel.sh`, `build_tar.sh`, AnyKernel3.
- Drivers/bringup importados do 6.12: SCSC Wi-Fi/BT (`drivers/net/wireless/scsc`, `drivers/misc/samsung/scsc*`), CPIF/modem, nanohub, fingerprint Goodix GW3X, vibrador DC/common, sensores (A96T3X6, SX9360), GPU Mali (b_r38p1/b_r49p1), cal-if/pmucal/acpm/ect, etc.

## Adaptações para 7.3

- `del_timer_sync` -> `timer_delete_sync` e `del_timer` -> `timer_delete` (drivers SCSC Wi-Fi/BT, modem, etc.).
- Remoção de include legado `linux/ion.h` no backend DMA-BUF da GPU (`gpexbe_dmabuf_v1.c`).
- Kconfig/Makefile reconectados para os drivers portados (soc/samsung cal-if/ect, scsc, nanohub, fingerprint, vibrator, sensors, GPU).
- DT: nós sem firmware/validação mantidos `status = "disabled"` (ex.: câmera, modem pendente). Nós incompatíveis com 7.3 base comentados/ajustados sem alterar elétrica.

## Regras de segurança (invioláveis)

- **Sem alterações** em pinagens, GPIOs, endereços I2C/SPI, reguladores, clocks ou propriedades elétricas em `.dts`/`.dtsi`.
- Nós sem firmware/driver/validação permanecem `status = "disabled"`.
- Sem Bazel/Kleaf; build via `make`.
- Limite de paralelismo: **`-j3`** (máquina com ~6 GiB RAM).

## Como compilar

```bash
# dependências (exemplo Debian/Ubuntu)
# sudo apt-get install -y clang lld llvm bc bison flex libssl-dev libelf-dev dwarves

export ARCH=arm64
export LLVM=1
export LLVM_IAS=1

make exynos850_a12s_defconfig
make -j3 Image.gz dtbs
```

Ou usar o script (já limitado a `-j3` por padrão):

```bash
./build_kernel.sh
```

Artefatos esperados:
- `arch/arm64/boot/Image.gz`
- `arch/arm64/boot/dts/exynos/exynos850-a12s.dtb`
- DTBOs em `arch/arm64/boot/dts/samsung/a12s/`

## Avisos

- Nenhum pino/endereço/regulador foi inventado; mudanças de DT foram apenas de compatibilidade/disable.
- Câmera e modem permanecem desabilitados até validação de firmware/driver/binding.
- Teste em hardware é obrigatório antes de considerar qualquer funcionalidade como válida.
