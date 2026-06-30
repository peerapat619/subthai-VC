GTA Vice City Thai Subtitle Mod (subthai)

วิธีติดตั้งแบบไม่ต้องใช้ PowerShell
1. เปิดโฟลเดอร์ subthai
2. คัดลอกไฟล์และโฟลเดอร์ทั้งหมดที่อยู่ข้างใน subthai
3. นำไปวางทับในโฟลเดอร์เกม Grand Theft Auto Vice City
4. เปิด gta-vc.exe แล้วทดสอบซับไทย

สำคัญ:
- ให้คัดลอกของข้างใน subthai ไปวางที่รากโฟลเดอร์เกม ไม่ใช่วางโฟลเดอร์ subthai ซ้อนเข้าไปเฉย ๆ
- แนะนำให้สำรองไฟล์ TEXT\american.gxt เดิมก่อนวางทับ ถ้าต้องการย้อนกลับ
- ชุดนี้ตั้งค่าสำหรับ GTA Vice City Steam ที่ใช้ CFont_PrintString=0x00550F30
- ไม่ต้องติดตั้ง FreeType / HarfBuzz / ASI Loader เพิ่ม เพราะรวมไฟล์ที่จำเป็นไว้แล้ว

ไฟล์หลัก:
- ThaiVCFont.asi = ตัวเรนเดอร์ซับไทย
- ThaiVCFont.ini = ค่าตำแหน่ง hook และฟอนต์
- dinput8.dll = ASI Loader
- TEXT\american.gxt = ไฟล์ข้อความ/ซับไทย
- thai_mod\font_patch\Sarabun\Sarabun-Regular.ttf = ฟอนต์ไทย

ถอน mod:
1. ลบ ThaiVCFont.asi และ ThaiVCFont.ini
2. ลบโฟลเดอร์ thai_mod
3. กู้คืน TEXT\american.gxt เดิมที่สำรองไว้
4. ถ้าไม่มี mod อื่นใช้ ASI Loader ค่อยลบ dinput8.dll และ DLL runtime ที่มากับแพ็กนี้
