"""
# sends one embedkit frame through waveshare USB-CAN-A & waits 4 the echo
"""

import sys
import time
import serial


TX_ID, RX_ID = 0x123, 0x321

# same crc8 as in embedkit, poly 0x07 & init 0
def crc8(data: bytes) -> int:
    crc = 0
    
    for b in data:
        crc ^= b
        
        for _ in range(8):
            crc = ((crc << 1) ^ (0x07 if crc & 0x80 else 0)) & 0xFF
            
    return crc

#data B of one can frame 4m adapter -> AA, C0|dlc, id lo, id hi, data, crc
def recv(s):
    # s.read(1) blocks until 1 B is received, returns b'' if timeout
    if s.read(1) != b'\xaa':
        return b""
    
    # Read the frame type and length
    kind = s.read(1)
    
    # Check if the frame is a CAN frame (0xC0-0xCF)
    if not kind or kind[0] & 0xF0 != 0xC0:
        return b""
    
    # Read the rest of the frame based on the length specified in the kind byte
    body = s.read((kind[0] & 0x0F) + 3)
    
    if len(body) < 3 or int.from_bytes(body[:2], 'little') != RX_ID:
        return b""
    
    return body[2:-1] # all after id lo, id hi, up to crc (not included)

s = serial.Serial(sys.argv[1] if len(sys.argv) > 1 else "/dev/ttyUSB0", 2000000, timeout=0.1)
# send config to 4m adapter, set can speed to 500k, enable can1, enable can echo
cfg = bytes([0x12, 0x03, 0x01]) + bytes(8) + bytes([0x00, 0x01]) + bytes(4)
# send config, where \xaa is start byte :)
s.write(b"\xaa\x55" + cfg + bytes([sum(cfg) & 0xFF]))
time.sleep(0.1)
s.reset_input_buffer()
msg = b"Hello, CAN!" # b before string means it's a bytes literal ie. bytes literally 
body = bytes([len(msg)]) + msg
# construct can frame, where \x7e is start byte, body is len + msg, crc8 is crc of body
frame = b"\x7e" + body + bytes([crc8(body)])

for i in range(0, len(frame), 8):
    chunk = frame[i:i+8] # we send only in 8B chunks, because can frame max dlc is 8
    # send can frame, where \xaa is start byte, 0xC0 is can frame type, 0x08 is dlc, 0x23 0x01 is id lo, id hi
    # where id lo is for TX_ID=0x123 who am i, id hi is for RX_ID=0x321 2 whom i send 
    s.write(bytes([0xAA, 0xC0 | len(chunk), TX_ID & 0xFF, TX_ID >> 8]) + chunk + b"\x55")
    time.sleep(0.002) # w/o this gap the adapter loses a frame now & then
    
got = b""
deadline = time.time() + 1.0

while len(got) < len(frame) and time.time() < deadline:
    got += recv(s)
    
print("echo ok" if got == frame else f"echo fail {got.hex(' ')}")