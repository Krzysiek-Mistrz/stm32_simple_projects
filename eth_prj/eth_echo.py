import socket


def crc8(data: bytes) -> int:
    """
    Calculates the CRC-8 checksum for the given 
    data using the polynomial 0x07.
    """
    
    crc = 0
    
    for b in data:
        crc ^= b
        
        for _ in range(8):
            # if the msb is set we shift left and xor with the polynomial 0x07
            crc = (crc << 1) ^ 0x07 if crc & 0x80 else crc << 1
            crc &= 0xFF
            
    return crc

payload = b'hello eth'
body = bytes([len(payload)]) + payload # bytes([len(payload)]) converts the length of the payload to a single byte and prepends it to the payload
frame = b'\x7e' + body + bytes([crc8(body)])
# AF_INET is the address family for IPv4 where address family is 
# the type of addresses that your socket can communicate w/. 
# SOCK_DGRAM is the socket type 4 UDP, which is a connectionless 
# protocol
s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
s.settimeout(1)
s.sendto(frame, ('192.168.50.10', 7))
got = s.recv(128)
print('echo ok' if got == frame else f'echo failed -> {got.hex(' ')}')
