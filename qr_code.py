import qrcode
import sys

def gerar_qr(nome, dados, box_size=2, border=2):
    qr = qrcode.QRCode(
        version=None,
        error_correction=qrcode.constants.ERROR_CORRECT_L,
        box_size=box_size,
        border=border,
    )
    qr.add_data(dados)
    qr.make(fit=True)

    matrix = qr.get_matrix()
    size = len(matrix) * box_size

    print(f"// {nome} - {size}x{size} pixels")
    print(f"static const uint8_t {nome}[] = {{")

    for row in matrix:
        expanded = []
        for cell in row:
            expanded.extend([cell] * box_size)

        for _ in range(box_size):
            byte = 0
            bytes_out = []
            for i, pixel in enumerate(expanded):
                if pixel:
                    byte |= (1 << (7 - (i % 8)))
                if (i + 1) % 8 == 0:
                    bytes_out.append(byte)
                    byte = 0
            print("  " + ", ".join(f"0x{b:02X}" for b in bytes_out) + ",")

    print("};\n")

# WiFi
gerar_qr(
    "qr_wifi",
    "WIFI:T:WPA;S:armacao;P:rosamagalhaes;;"
)

# Páginas
gerar_qr(
    "qr_site",
    "https://barracao.exp"
)

gerar_qr(
    "qr_config",
    "http://192.168.4.1"
)