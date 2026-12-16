import serial,time,re,sys
sys.stdout.reconfigure(encoding="utf-8",errors="replace")
s=serial.Serial("COMx",115200,timeout=0.3); s.setDTR(False); s.setRTS(True); time.sleep(0.1); s.setRTS(False)
t=time.time(); buf=b""
while time.time()-t<float(sys.argv[1] if len(sys.argv)>1 else 30): buf+=s.read(4096)
txt=re.sub(r"\x1b\[[0-9;]*m","",buf.decode(errors="replace"))
for l in txt.splitlines():
    if re.search(r"rst:|wifi|IP Address|Connected|SSID|ultrasonic|Mesafe|Doluluk|Found|- |Disconnect|reason|auth|Trying|connect|\[E\]|\[W\]|web_server|Address",l,re.I): print(l[:170])
