# armacao

Template de firmware para ESP32-S3 com WiFi manager + OTA integrados.

---

## Por que usar WSL2?

O desenvolvimento para ESP32 no Windows tem alguns atritos que o WSL2 resolve:

- **Toolchain Linux nativa** — o ecossistema do PlatformIO/ESP-IDF foi construído para Linux. No Windows puro, paths longos, permissões e diferenças de shell causam erros difíceis de depurar.
- **Compilação mais rápida** — o sistema de arquivos ext4 do WSL2 é significativamente mais rápido que o NTFS para operações de build com muitos arquivos pequenos.
- **Ambiente reproduzível** — o mesmo comando funciona igual no WSL2 e em qualquer máquina Linux/Mac, facilitando colaboração e CI.
- **VS Code integrado** — a extensão Remote - WSL faz o VS Code rodar no contexto Linux transparentemente, sem diferença de experiência em relação ao desenvolvimento nativo.

A única fricção do WSL2 para hardware é o USB, que o Windows não encaminha automaticamente — resolvido com `usbipd`. Para OTA (WiFi), o modo `mirrored` de rede e uma regra de firewall resolvem o isolamento de rede.

---

## Configuração do ambiente (WSL2 + Windows)

### 1. Instalar usbipd (uma vez)

No PowerShell como administrador:

```powershell
winget install usbipd
```

Necessário para encaminhar USB do Windows para o WSL.

---

### 2. Configurar WSL2 (~/.wslconfig)

Em `C:\Users\<usuario>\.wslconfig`, garantir:

```ini
[wsl2]
networkingMode=mirrored
```

Depois reiniciar o WSL:

```powershell
wsl --shutdown
```

O modo `mirrored` faz o WSL compartilhar a interface de rede do Windows, permitindo que o upload OTA alcance dispositivos na rede local (192.168.x.x).

---

### 3. Regra de firewall para OTA (uma vez)

No PowerShell como administrador:

```powershell
New-NetFirewallRule -DisplayName "PlatformIO OTA" -Direction Inbound -Protocol TCP -LocalPort 10000-65535 -RemoteAddress 192.168.1.0/24 -Action Allow
```

Permite que o ESP32 conecte de volta ao WSL durante o upload OTA.

> Para o upload OTA funcionar, conecte o computador no **2.4GHz**. No 5GHz o upload falha — provavelmente porque o roteador não roteia tráfego entre as duas bandas de forma transparente. A regra de firewall funciona independente da banda, pois é baseada na subnet (`192.168.1.0/24`).

---

### 4. Auto-attach USB ao login (já configurado)

O script `C:\Users\<usuario>\scripts\auto-attach-esp32.ps1` roda agendado no login e monitora conexões USB do ESP32 (VID `303a`), anexando automaticamente ao WSL via `usbipd`.

Para verificar ou recriar a tarefa agendada, no PowerShell como administrador:

```powershell
$action  = New-ScheduledTaskAction -Execute "powershell.exe" `
             -Argument "-WindowStyle Hidden -File C:\Users\<usuario>\scripts\auto-attach-esp32.ps1"
$trigger = New-ScheduledTaskTrigger -AtLogOn
Register-ScheduledTask -TaskName "AutoAttachESP32" -Action $action -Trigger $trigger -RunLevel Highest
```

---

## Upload de firmware

### Primeiro boot (cabo USB)

```
PlatformIO > env:serial > Upload
```

Ou: `pio run -e serial -t upload`

### A partir do segundo boot (OTA)

Com o ESP32 conectado ao WiFi, o IP aparece no display. Atualizar o `upload_port` em `platformio.ini` se necessário e:

```
PlatformIO > env:ota > Upload
```

Ou: `pio run -e ota -t upload`

> Todo firmware novo subido via OTA deve manter `wifiOTA.handle()` no `loop()`, senão perde a capacidade OTA e precisa voltar ao cabo.

---

## Estrutura do projeto

```
armacao/
├── platformio.ini        # envs: serial / ota
├── include/
│   ├── WifiOTA.h         # WiFi manager + OTA (interface)
│   ├── Display.h         # wrapper U8g2
│   ├── Screens.h         # telas do display (interface)
│   └── icons.h           # bitmaps e QR codes
└── src/
    ├── WifiOTA.cpp       # WiFi manager + OTA (implementação)
    ├── Display.cpp       # wrapper U8g2
    ├── Screens.cpp       # telas do display (implementação)
    └── main.cpp          # configuração + app
```

O `main.cpp` registra os callbacks e adiciona o código do app no `loop()`. Telas ficam em `Screens.cpp`, lógica de WiFi/OTA em `WifiOTA.cpp` — o `main.cpp` não precisa saber dos detalhes de nenhum dos dois.

## Callbacks disponíveis

| método | quando dispara |
|--------|---------------|
| `onAP(ip)` | AP ativo, nenhum cliente conectado |
| `onClient()` | cliente conectou ao AP |
| `onConnecting(ssid)` | tentando conectar à rede salva |
| `onConnected(ssid)` | conectado, OTA disponível |
| `onError(ssid)` | timeout de conexão |
| `onOTAProgress(bytes, total)` | durante o flash OTA |
