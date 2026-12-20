from packet import encode, make_session_id

if __name__ == "__main__":
    sid = make_session_id("test")
    data = encode(0x01, sid, 0x1234,
    0x01020304, 0xA1B2C3D4, 0x01, {})
    
    print(", ".join(f"0x{b:02x}" for b in data))
    print()
    print(", ".join(f"0x{b:02x}" for b in sid))
    print(len(data))