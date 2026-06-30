<img width="1054" height="1492" alt="614716574-a7c37ad9-4f56-4e0f-b8d9-750a7069aa9c" src="https://github.com/user-attachments/assets/865c5463-4118-43ee-a2eb-09f7bafd17e1" />



GTA Vice City Thai Subtitle Mod (subthai)

วิธีติดตั้ง:
1. เปิดโฟลเดอร์ subthai
2. คัดลอกไฟล์และโฟลเดอร์ทั้งหมดที่อยู่ข้างใน subthai
3. นำไปวางทับในโฟลเดอร์เกม Grand Theft Auto Vice City
4. เปิด gta-vc.exe แล้วทดสอบซับไทย
<img width="1486" height="747" alt="image" src="https://github.com/user-attachments/assets/7e64d19b-42bc-4c13-9bbd-2919bd418e00" />

https://www.nexusmods.com/grandtheftautovicecity/mods/719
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

# SubThai VC

Thai Subtitle Mod for Grand Theft Auto: Vice City

## Overview

SubThai VC is a fan-made modification that adds Thai subtitles to Grand Theft Auto: Vice City, allowing Thai players to enjoy the story and missions more easily.

The project focuses on translating in-game dialogue, mission text, and story content while preserving the original gameplay experience.

## Features

* 🇹🇭 Thai subtitles for story missions
* 🎮 Compatible with GTA Vice City (Classic Version)
* 📝 Improved readability for Thai players
* 🔧 Easy installation and removal
* 💾 Backup and restore support

## Requirements

* Grand Theft Auto: Vice City (PC)
* Windows 7 / 8 / 10 / 11
* PowerShell enabled

## Installation

1. Download or clone this repository.

```bash
git clone https://github.com/peerapat619a/subthai-VC.git
```

2. Copy the mod files into your GTA Vice City installation directory.

3. Run the installer script:

```powershell
powershell -ExecutionPolicy Bypass -File .\THAIGTAVC\Install_ThaiGTAVC.ps1
```

4. Launch GTA Vice City and enjoy the Thai subtitles.

## Restore Original Files

To remove the mod and restore the original game files:

```powershell
powershell -ExecutionPolicy Bypass -File .\THAIGTAVC\Restore_Original.ps1
```

## Project Structure

```text
subthai-VC/
├── THAIGTAVC/
│   ├── Install_ThaiGTAVC.ps1
│   ├── Restore_Original.ps1
│   └── Translation Files
├── README.md
└── LICENSE
```

## Screenshots

Add screenshots here:

```text
screenshots/
├── mission-subtitle.png
├── dialogue-subtitle.png
└── gameplay.png
```

## Disclaimer

This project is a fan-made modification and is not affiliated with Rockstar Games.

Grand Theft Auto and Vice City are trademarks of Rockstar Games and Take-Two Interactive.

## Contributing

Contributions, bug reports, and translation improvements are welcome.

1. Fork the repository
2. Create a new branch
3. Commit your changes
4. Open a Pull Request

## Author

Developed by Peerapat

GitHub:
https://github.com/peerapat619a

## License

This project is provided for educational and community purposes.

## Disclaimer

This project is an unofficial fan-made Thai translation mod for Grand Theft Auto: Vice City.

This project is not affiliated with, endorsed by, sponsored by, or approved by Rockstar Games or Take-Two Interactive.

Grand Theft Auto, Vice City, Rockstar Games, and all related trademarks, logos, characters, audio, and game assets are the property of their respective owners.

This repository contains only fan-created modifications and translation work. Ownership of the original game and its assets remains with Rockstar Games and Take-Two Interactive.

Users must own a legitimate copy of Grand Theft Auto: Vice City to use this mod.

## 🙏 Credits

Special thanks to the creators and contributors whose work helped inspire and support the development of this project.

### Thai Translation Mod Inspiration

This project was inspired in part by the Thai translation modding community and previous Thai localization projects for Grand Theft Auto.

Special thanks to the author of the Thai Translation Mod for Grand Theft Auto: The Trilogy – The Definitive Edition on Nexus Mods:

🔗 https://www.nexusmods.com/grandtheftautothetrilogy/mods/449

Their work helped demonstrate the possibility of bringing Thai language support to Grand Theft Auto titles and inspired further community-driven localization efforts.

### Font & Open Source Components

* Sarabun Font Project
* ASI Loader Community Tools
* Open-source libraries used for Thai text rendering

### Community

Thanks to all players, testers, translators, and members of the GTA modding community who provided feedback and helped improve the mod. Grand Theft Auto modding has a long history of community-created content and collaboration.

