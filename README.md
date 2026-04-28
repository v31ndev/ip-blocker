# v31n's IP Blocker

A lightweight tool to block all outgoing and incoming connections to specific IP addresses and domains by modifying the system's hosts file.
**WORKS ONLY ON WINDOWS**

## Usage

> **Note:** This program requires **Administrator/Root privileges** to modify system networking files.

1. Create `sites.txt` file in the same directory as the executable. This file will work as a list
2. Write all the IPs and domains you want to block (one per line). Example:

   ```plaintext
   instagram.com
   www.youtube.com
   142.251.209.14
   ```
3. Run by typing `ipblocker.exe` into terminal/CMD and let the program to finish.

### Restoring default hosts file

Make sure `hosts.bak` is in the same directory as the executable and select the "*restore*" option in program's main menu.

## Build Instructions

1. Open terminal in the repo's root folder
2. Compile by running:

   ```bash
   make
   ```
3. The program will be compiled into `\build\` directory.

## Notes

* **This project was originally created on 20.12.2025 and 21.12.2025; I'm uploading it to GitHub just for archival purposes**

### **⚠ DISCLAIMER! ⚠**

**Use at your own risk**. This software modifies system-level network configurations. The developer **is not responsible** for any system damage, network loss, or data issues caused by this program.
By using this software, you acknowledge that you are responsible for any changes made to your system's network configuration.
If you fail to make a backup of the original `hosts` file, you can download the provided `hosts.bak` with this repository and run the program's restoration process.
