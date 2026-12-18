import serial, struct, sys, zlib

PORT, BIN = sys.argv[1], sys.argv[2]
VERSION   = int(sys.argv[3]) if len(sys.argv) > 3 else 1
ACK, CHUNK = 0x79, 256

data = open(BIN, "rb").read()
data += b"\xFF" * (-len(data) % 4)          # pad to a multiple of 4 bytes
crc = zlib.crc32(data)

with serial.Serial(PORT, 115200, timeout=10) as s:
    s.reset_input_buffer()

    def wait_ack(step):
        b = s.read(1)
        if not b or b[0] != ACK:
            sys.exit(f"\nFailed at {step}: got {b!r}")

    s.write(struct.pack("<III", len(data), VERSION, crc))   # size, version, crc
    wait_ack("erase")

    for off in range(0, len(data), CHUNK):
        s.write(data[off:off + CHUNK])
        wait_ack(f"offset {off}")
        print(f"\r{min(off + CHUNK, len(data))}/{len(data)} bytes", end="")

    wait_ack("CRC verify")

print(f"\nDone. v{VERSION} installed, CRC 0x{crc:08X}.")