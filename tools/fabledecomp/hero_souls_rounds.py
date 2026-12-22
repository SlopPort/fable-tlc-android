import struct,re,sys
b=bytes.fromhex(open("C:/Users/USER/AppData/Local/Temp/hs.hex").read())
for m in re.finditer(rb"\xec\x1b\x7e\xbe|\xa7\xde\x5b\x23|(CREATURE_\w+)\0....(HS\w+)\0....(....)",b,re.S):
  if m[1]:print("   ",struct.unpack("<I",m[3])[0],m[1].decode(),m[2].decode())
  else:print("ROUND" if m[0][0]==0xec else "  wave")
