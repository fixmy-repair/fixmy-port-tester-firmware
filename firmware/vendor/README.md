# Vendor sources

- `HDSC/`: `HC32F460KETA.h`, generic HC32F460 header, and system source from
  [HDSC HC32F460 device pack 1.0.11](https://github.com/hdscmcu/pack/blob/master/HDSC.HC32F460.1.0.11.pack).
  Pack SHA-256: `43ed3801ae30013f1c0008e7be7b70f19acb14cf78cd7233c3e2edcdfebc8173`.
  License: [BSD 3-Clause](HDSC/LICENSE).
- `CMSIS/`: `core_cm4.h` and its GNU dependencies from
  [Arm CMSIS 5.9.0](https://github.com/ARM-software/CMSIS_5/tree/5.9.0/CMSIS/Core/Include),
  commit `2b7495b8535bdcb306dac29b9ded4cfb679d7e5c`.
  License: [CMSIS license](CMSIS/LICENSE.txt).

These headers define MCU registers and Cortex-M4 features. They do not supply
the Tail Plug board wiring or its application drivers.

- The compiled core and 16 peripheral modules in `HDSC/hc32_ll_driver/`, and the compiled
  `HDSC/hc32_ddl_soc/hc32f460.h`, are from the official
  [HC32F460 DDL 3.2.0 package](https://oss-nc-beijing-2.cecloudcs.com/doc-hc/HC32F460_DDL_Rev3.2.0.zip).
  Its SHA-512 is
  `4e656d96dfc55555064e3311578fb19bbc812e18c313f6e42136b8d7a1f4334a9ced2a9f35abd91042c8ab8362c4ced80fb462c591f02eb18fec09d1bf612169`,
  verified against the publisher's adjacent `.sha512` file. The remaining
  low level and SoC files were initially imported from the
  [Zephyr HC32F460 HAL](https://github.com/zephyrproject-rtos/hal_xhsc/tree/a84e04900616f68097d80cda2e89eaa8af3afadd/hc32_ddl/hc32f460),
  commit `a84e04900616f68097d80cda2e89eaa8af3afadd`. The official copy
  fixes several renamed USB register identifiers in that import.
- `HDSC/usb_device_lib/` contains the device core and single CDC class from
  the same official DDL 3.2.0 package. `../reference/hc32_usb_dev_cdc/`
  contains the matching vendor example. The example's serial bridge is
  reference material; the Tail Plug uses its own command protocol.

The driver and USB middleware headers identify Xiaohua Semiconductor as
copyright holder and BSD 3-Clause as their license. Original notices are
retained. Some files in the Zephyr `soc` directory use Apache 2.0 notices.

The binary embeds HDSC source paths and `DDL_ASSERT` line numbers. In
[vendor_symbol_map.tsv](../../recovered/vendor_symbol_map.tsv), 75 names
match `DDL_ASSERT` statements on the exact same source lines; six more have
the same statement one to two lines away and matching decompiled behavior.
The match supports using these routines as recovered driver source. It does
not prove compiler flags or identify the Tail Plug application code.
