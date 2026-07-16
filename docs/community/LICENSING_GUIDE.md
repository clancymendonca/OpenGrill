# OpenGrill Licensing Guide ⚖️

OpenGrill is a multi-disciplinary open-source project combining micro-controller firmware, web APIs, mobile interfaces, and physical hardware designs (PCB schematics and CAD enclosures). Due to the diverse nature of these components, we implement a **multi-licensing model** to ensure protection, permissiveness, and collaboration.

---

## 📋 Licensing Matrix

| Subsystem | Folder | Recommended License | Type | Rationale |
| --- | --- | --- | --- | --- |
| **Firmware** | `/firmware` | **Apache License 2.0** | Permissive with Patents | Grants patent rights, protecting developers and users of physical micro-controllers. |
| **Backend API** | `/backend` | **MIT License** | Highly Permissive | Standard in the Python and FastAPI ecosystem. Lightweight and business-friendly. |
| **Mobile App** | `/mobile` | **MIT License** | Highly Permissive | Matches the React Native and Expo packaging ecosystem. Lightweight. |
| **CAD & PCB** | `/cad`, `/pcb` | **CERN-OHL-W v2** | Weakly Reciprocal (Hardware) | Designed specifically for open hardware. Ensures design updates are shared back. |
| **Documentation** | `/docs` | **CC-BY-4.0** | Creative Commons | Encourages sharing, guides integration, and ensures attribution to the project. |

---

## 🔍 Detailed License Breakdown

### 1. Firmware: Apache License 2.0
* **Why it was chosen**: The firmware runs on physical hardware micro-controllers (ESP32-S3). Traditional licenses like MIT do not address **patents**.
* **Key protections**:
  - **Explicit Patent Grant**: Every contributor explicitly grants patent rights to users, protecting them from downstream patent litigation.
  - **Contributor Protections**: Clearly states that code is provided "as is" without warranty.
  - **Reusability**: Permissive, allowing commercial integration into closed-source systems as long as copyrights are preserved.

### 2. Backend and Mobile: MIT License
* **Why it was chosen**: The MIT License is the most widely adopted license in the modern web development and mobile client ecosystem.
* **Key protections**:
  - **Extremely Permissive**: Allows anyone to copy, modify, distribute, publish, or sell the software.
  - **Ecosystem Match**: FastAPI and React Native rely heavily on libraries licensed under MIT or similar permissive terms. Using MIT ensures maximum compatibility.

### 3. CAD & PCB (Open Hardware): CERN-OHL-W v2 (Weakly Reciprocal)
* **Why it was chosen**: Standard software licenses (like MIT or GPL) do not map well to physical items. The **CERN Open Hardware Licence (CERN-OHL)** was built by the European Organization for Nuclear Research specifically for electronic designs and hardware.
* **Why the Weakly Reciprocal (W) variant**:
  - **Design Share-Back**: If someone modifies the PCB schematics or the CAD casing files, they **must** make those modified design files available under CERN-OHL-W v2.
  - **Commercial Integration**: It allows companies to manufacture the physical boards or cases commercially. It does not force the rest of their proprietary software or wrapper systems to become open source, but does keep the core board open.

### 4. Documentation: Creative Commons Attribution 4.0 International (CC-BY-4.0)
* **Why it was chosen**: Standard copyright is too restrictive, and software licenses are not designed for prose or engineering SOPs.
* **Key protections**:
  - **Freedom to Share**: Anyone can copy, redistribute, remix, or build upon the guides and drawings.
  - **Attribution**: Anyone who uses or distributes the documentation must give appropriate credit to OpenGrill.
