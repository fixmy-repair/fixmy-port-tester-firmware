"""Compare portable scan source against the recovered stock Thumb routines."""

import shutil
import struct
import subprocess
import unittest
import ctypes
from pathlib import Path

from build_probe import BUILD, read_elf
from emulate_probe import (
    ADC_RECORD, RESULTS, STOCK_UI, ProbeEmulator, UC_ARM_REG_R0,
    UC_ARM_REG_S0,
)


HERE = Path(__file__).resolve().parent
SELECTOR_BITS = {
    (0, 0x100): 0, (1, 0x8000): 1, (1, 0x4000): 2,
    (2, 0x2000): 3, (2, 0x4000): 4, (2, 0x8000): 5,
}
LIGHTNING_RESULTS = 0x1FFF8118


def float_result(emulator: ProbeEmulator) -> float:
    bits = emulator.uc.reg_read(UC_ARM_REG_S0)
    return struct.unpack("<f", struct.pack("<I", bits))[0]


class ScanModelTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls) -> None:
        gcc = shutil.which("arm-none-eabi-gcc")
        if gcc is None:
            raise RuntimeError("GNU Arm Embedded Toolchain is required")
        BUILD.mkdir(exist_ok=True)
        elf = BUILD / "scan-model.elf"
        subprocess.run([
            gcc, "-mcpu=cortex-m4", "-mthumb", "-mfpu=fpv4-sp-d16",
            "-mfloat-abi=hard", "-Os", "-ffreestanding", "-fno-builtin",
            "-nostdlib", "-T", str(HERE / "scan_model.ld"),
            str(HERE / "scan_model.c"), "-o", str(elf),
        ], check=True)
        base, code, cls.symbols = read_elf(elf)
        cls.emulator = ProbeEmulator()
        cls.emulator.uc.mem_write(base, code)

    def test_selector_matches_all_stock_gpio_write_patterns(self) -> None:
        emulator = self.emulator
        for position in range(1, 21):
            emulator.scan_position = position - 1
            events = emulator.call(0x10B60)
            stock_bits = 0
            for name, port, mask, *_ in events:
                if name == "selector_s":
                    stock_bits |= 1 << SELECTOR_BITS[(port, mask)]
            emulator.call(self.symbols["scan_selector_bits"], r0=position)
            self.assertEqual(emulator.uc.reg_read(UC_ARM_REG_R0), stock_bits,
                             f"selector position {position}")

    def test_scan_tick_matches_stock_store_then_select_order(self) -> None:
        emulator = self.emulator
        position_address = 0x20010000
        latest_address = 0x20011000
        emulator.scan_position = 0
        emulator.uc.mem_write(position_address, b"\x00")
        emulator.uc.mem_write(latest_address, bytes(20 * 4))
        for slot in range(20):
            emulator.uc.mem_write(RESULTS + slot * 0x20 + 4,
                                  bytes(4))
        for step in range(22):
            emulator.set_adc_record(primary=1.2 + step * 0.01,
                                    offset_a=0.15, offset_b=0.25)
            events = emulator.call(0x10B60, execute_store=True)
            stock_bits = 0
            for name, port, mask, *_ in events:
                if name == "selector_s":
                    stock_bits |= 1 << SELECTOR_BITS[(port, mask)]
            emulator.call(self.symbols["scan_step"], r0=position_address,
                          r1=ADC_RECORD, r2=latest_address)
            self.assertEqual(emulator.uc.mem_read(position_address, 1)[0],
                             emulator.scan_position, f"position step {step}")
            self.assertEqual(emulator.uc.reg_read(UC_ARM_REG_R0), stock_bits,
                             f"selector step {step}")
            for position in range(1, 21):
                slot = position + 9 if position <= 10 else position - 11
                modeled = struct.unpack("<f", emulator.uc.mem_read(
                    latest_address + slot * 4, 4))[0]
                actual = emulator.read_latest_sample(position)
                self.assertAlmostEqual(modeled, actual, places=5,
                                       msg=f"sample {position} step {step}")

    def test_measurement_matches_stock_slot_and_subtraction(self) -> None:
        emulator = self.emulator
        emulator.set_adc_record(primary=1.5, offset_a=0.2, offset_b=0.3)
        for position in range(1, 21):
            emulator.call(self.symbols["scan_result_slot"], r0=position)
            slot = emulator.uc.reg_read(UC_ARM_REG_R0)
            self.assertEqual(slot, position + 9 if position <= 10
                             else position - 11)
            emulator.call(self.symbols["scan_result_from_adc"],
                          r0=position, r1=ADC_RECORD)
            modeled = float_result(emulator)
            emulator.call(0x110C4, r0=position, execute_store=True)
            self.assertAlmostEqual(modeled,
                                   emulator.read_latest_sample(position),
                                   places=5)

    def test_adc_scaling_matches_stock_service(self) -> None:
        emulator = self.emulator
        counts = (0, 100, 512, 1024, 2048, 4095)
        emulator.adc_counts = counts
        try:
            emulator.call(0x5FB8)
        finally:
            emulator.adc_counts = None
        for index, count in enumerate(counts):
            stock = struct.unpack(
                "<f", emulator.uc.mem_read(ADC_RECORD + index * 4, 4)
            )[0]
            emulator.call(self.symbols["scan_adc_volts"], r0=count)
            self.assertAlmostEqual(float_result(emulator), stock, places=5)

    def test_lightning_slots_match_stock_store(self) -> None:
        emulator = self.emulator
        for position in range(1, 21):
            emulator.set_adc_record(primary=1.1, offset_a=0.2,
                                    offset_b=0.3, lightning=position * 0.04)
            emulator.call(0x110C4, r0=position, execute_store=True)
            emulator.call(self.symbols["scan_lightning_slot"], r0=position)
            slot = emulator.uc.reg_read(UC_ARM_REG_R0)
            if 13 <= position <= 19:
                expected = 18 - position if position <= 18 else 6
                self.assertEqual(slot, expected)
                emulator.call(self.symbols["scan_lightning_result_from_adc"],
                              r0=position, r1=ADC_RECORD)
                stock = struct.unpack("<f", emulator.uc.mem_read(
                    LIGHTNING_RESULTS + expected * 0x20 + 4, 4))[0]
                self.assertAlmostEqual(float_result(emulator), stock,
                                       places=5)
            else:
                self.assertEqual(slot, 0xFFFFFFFF)

    def test_lightning_finalizer_matches_stock_states(self) -> None:
        emulator = self.emulator
        samples_address = 0x20010000
        averages_address = 0x20011000
        states_address = 0x20012000
        samples = []
        for slot in range(7):
            five = ((0.84,) * 5 if slot in (0, 5) else
                    (0.07,) * 5 if slot == 1 else
                    (3.3,) * 5)
            samples.extend(five)
            emulator.uc.mem_write(LIGHTNING_RESULTS + slot * 0x20 + 8,
                                  struct.pack("<5f", *five))
        emulator.uc.mem_write(LIGHTNING_RESULTS, bytes((5, 1)))
        STOCK_UI.pop(0xF1C4, None)
        try:
            emulator.call(0xF1C4, r0=LIGHTNING_RESULTS,
                          max_instructions=800000)
        finally:
            STOCK_UI[0xF1C4] = "finalize_lightning"
        emulator.uc.mem_write(samples_address, struct.pack("<35f", *samples))
        emulator.call(self.symbols["scan_finalize_lightning"],
                      r0=samples_address, r1=averages_address,
                      r2=states_address)
        self.assertEqual(emulator.uc.reg_read(UC_ARM_REG_R0), 1)
        self.assertEqual(emulator.uc.mem_read(LIGHTNING_RESULTS, 2),
                         bytes((0, 0)))
        for slot in range(7):
            stock_average = struct.unpack("<f", emulator.uc.mem_read(
                LIGHTNING_RESULTS + slot * 0x20 + 0x1C, 4))[0]
            model_average = struct.unpack("<f", emulator.uc.mem_read(
                averages_address + slot * 4, 4))[0]
            self.assertAlmostEqual(model_average, stock_average, places=5)
            stock_state = emulator.uc.mem_read(
                LIGHTNING_RESULTS + slot * 0x20 + 0x20, 1)[0]
            model_state = emulator.uc.mem_read(states_address + slot, 1)[0]
            self.assertEqual(model_state, stock_state, slot)

    def test_lightning_retries_unstable_sweep_then_finishes(self) -> None:
        emulator = self.emulator
        model = 0x20014000
        emulator.uc.mem_write(model, bytes(208))
        emulator.uc.mem_write(model + 1, b"\x01")
        emulator.uc.mem_write(LIGHTNING_RESULTS, bytes((0, 1)))
        STOCK_UI.pop(0xF1C4, None)
        try:
            for sweep in range(12):
                for slot in range(7):
                    value = (1.1 if sweep == 4 and slot == 0 else
                             0.5 if slot == 0 else 0.84)
                    packed = struct.pack("<f", value)
                    emulator.uc.mem_write(
                        LIGHTNING_RESULTS + slot * 0x20 + 4, packed)
                    emulator.uc.mem_write(model + 4 + slot * 4, packed)
                emulator.call(0xF1C4, r0=LIGHTNING_RESULTS,
                              max_instructions=800000)
                emulator.call(self.symbols["scan_capture_lightning"],
                              r0=model)
                self.assertEqual(emulator.uc.mem_read(model, 2),
                                 emulator.uc.mem_read(LIGHTNING_RESULTS, 2),
                                 f"sweep {sweep}")
                if sweep == 5:
                    self.assertEqual(emulator.uc.mem_read(model, 2),
                                     bytes((0, 1)))
            self.assertEqual(emulator.uc.mem_read(model, 2), bytes((0, 0)))
        finally:
            STOCK_UI[0xF1C4] = "finalize_lightning"

    def test_classifier_matches_stock_representative_cases(self) -> None:
        emulator = self.emulator
        samples_address = 0x20010000
        cases = (
            ((0.07,) * 5, 0.07),
            ((0.08,) * 5, 0.08),
            ((0.84,) * 5, 0.84),
            ((2.99,) * 5, 2.99),
            ((3.0,) * 5, 3.0),
            ((0.5,) * 4 + (0.9,), 0.58),
            ((0.5,) * 4 + (1.1,), 0.62),
        )
        for samples, average in cases:
            emulator.uc.mem_write(samples_address,
                                  struct.pack("<5f", *samples))
            emulator.uc.reg_write(
                UC_ARM_REG_S0,
                struct.unpack("<I", struct.pack("<f", average))[0],
            )
            emulator.call(0xE54C, r0=samples_address)
            stock = emulator.uc.reg_read(UC_ARM_REG_R0)
            emulator.uc.reg_write(
                UC_ARM_REG_S0,
                struct.unpack("<I", struct.pack("<f", average))[0],
            )
            emulator.call(self.symbols["scan_classify_samples"],
                          r0=samples_address)
            self.assertEqual(emulator.uc.reg_read(UC_ARM_REG_R0), stock,
                             (samples, average))

    def test_classifier_matches_stock_threshold_neighbors(self) -> None:
        emulator = self.emulator
        samples_address = 0x20010000

        def neighbors(value: float) -> tuple[float, float, float]:
            bits = struct.unpack("<I", struct.pack("<f", value))[0]
            return tuple(struct.unpack("<f", struct.pack("<I", item))[0]
                         for item in (bits - 1, bits, bits + 1))

        cases = []
        for threshold in (0.08, 3.0):
            for average in neighbors(threshold):
                cases.append(((average,) * 5, average))
        for last in neighbors(1.0):
            samples = (0.5,) * 4 + (last,)
            average = sum(samples) / 5
            cases.append((samples, average))
        cases.extend([
            ((0.5, 0.5, 0.5, 0.5, 0.99), 0.598),
            ((0.5, 0.5, 0.5, 0.5, 1.01), 0.602),
        ])
        for samples, average in cases:
            emulator.uc.mem_write(samples_address,
                                  struct.pack("<5f", *samples))
            average_bits = struct.unpack("<I", struct.pack("<f", average))[0]
            emulator.uc.reg_write(UC_ARM_REG_S0, average_bits)
            emulator.call(0xE54C, r0=samples_address)
            stock = emulator.uc.reg_read(UC_ARM_REG_R0)
            emulator.uc.reg_write(UC_ARM_REG_S0, average_bits)
            emulator.call(self.symbols["scan_classify_samples"],
                          r0=samples_address)
            self.assertEqual(emulator.uc.reg_read(UC_ARM_REG_R0), stock,
                             (samples, average))

    def test_all_finalized_type_c_slots_match_stock(self) -> None:
        emulator = self.emulator
        samples_address = 0x20010000
        averages_address = 0x20011000
        states_address = 0x20012000
        samples = []
        for slot in range(20):
            five = ((3.3,) * 5 if slot % 4 == 0 else
                    (0.07,) * 5 if slot % 4 == 1 else
                    (0.84,) * 5 if slot % 4 == 2 else
                    (0.5, 0.5, 0.5, 0.5, 1.1))
            samples.extend(five)
            emulator.uc.mem_write(RESULTS + slot * 0x20 + 8,
                                  struct.pack("<5f", *five))
        emulator.uc.mem_write(RESULTS, bytes((5, 1)))
        emulator.call(0x10294, r0=RESULTS, execute_finalize=True)
        emulator.uc.mem_write(samples_address, struct.pack("<100f", *samples))
        emulator.call(self.symbols["scan_finalize_type_c"],
                      r0=samples_address, r1=averages_address,
                      r2=states_address)
        for slot in range(20):
            stock_average = struct.unpack("<f", emulator.uc.mem_read(
                RESULTS + slot * 0x20 + 0x1C, 4))[0]
            model_average = struct.unpack("<f", emulator.uc.mem_read(
                averages_address + slot * 4, 4))[0]
            self.assertAlmostEqual(model_average, stock_average, places=5,
                                   msg=f"average slot {slot}")
            stock_state = emulator.uc.mem_read(
                RESULTS + slot * 0x20 + 0x20, 1)[0]
            model_state = emulator.uc.mem_read(states_address + slot, 1)[0]
            self.assertEqual(model_state, stock_state,
                             f"classification slot {slot}")

    def test_five_sweeps_and_completion_match_stock(self) -> None:
        class ScanState(ctypes.Structure):
            _fields_ = [
                ("capture_count", ctypes.c_uint8),
                ("active", ctypes.c_uint8),
                ("reserved", ctypes.c_uint8 * 2),
                ("latest", ctypes.c_float * 20),
                ("samples", ctypes.c_float * 100),
                ("averages", ctypes.c_float * 20),
                ("states", ctypes.c_uint8 * 20),
            ]

        emulator = self.emulator
        model_address = 0x20013000
        emulator.uc.mem_write(model_address, bytes(ctypes.sizeof(ScanState)))
        emulator.uc.mem_write(model_address + ScanState.active.offset, b"\x01")
        emulator.uc.mem_write(RESULTS, bytes((0, 1)))
        for sweep in range(6):
            for slot in range(20):
                value = (3.3 if slot % 4 == 0 else
                         0.07 if slot % 4 == 1 else
                         0.84 + sweep * 0.001)
                packed = struct.pack("<f", value)
                emulator.uc.mem_write(RESULTS + slot * 0x20 + 4, packed)
                emulator.uc.mem_write(
                    model_address + ScanState.latest.offset + slot * 4,
                    packed)
            emulator.call(0x10294, r0=RESULTS, execute_finalize=True)
            emulator.call(self.symbols["scan_capture_type_c"],
                          r0=model_address)
            self.assertEqual(emulator.uc.mem_read(
                model_address + ScanState.capture_count.offset, 1)[0],
                emulator.uc.mem_read(RESULTS, 1)[0], f"count sweep {sweep}")
            self.assertEqual(emulator.uc.mem_read(
                model_address + ScanState.active.offset, 1)[0],
                emulator.uc.mem_read(RESULTS + 1, 1)[0],
                f"active sweep {sweep}")
        for slot in range(20):
            for sample in range(5):
                stock = emulator.uc.mem_read(
                    RESULTS + slot * 0x20 + 8 + sample * 4, 4)
                model = emulator.uc.mem_read(
                    model_address + ScanState.samples.offset +
                    (slot * 5 + sample) * 4, 4)
                self.assertEqual(model, stock, (slot, sample))
            stock_average = emulator.uc.mem_read(
                RESULTS + slot * 0x20 + 0x1C, 4)
            model_average = emulator.uc.mem_read(
                model_address + ScanState.averages.offset + slot * 4, 4)
            self.assertEqual(model_average, stock_average, slot)
            stock_state = emulator.uc.mem_read(
                RESULTS + slot * 0x20 + 0x20, 1)
            model_state = emulator.uc.mem_read(
                model_address + ScanState.states.offset + slot, 1)
            self.assertEqual(model_state, stock_state, slot)


if __name__ == "__main__":
    unittest.main()
