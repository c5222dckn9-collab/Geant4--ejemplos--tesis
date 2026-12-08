import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
from pathlib import Path

# 1. Cargar datos de la simulación
csv_path = Path("build/resultados_wls.csv")
if not csv_path.exists():
    raise FileNotFoundError(f"No se encontró el archivo {csv_path}. Ejecuta primero ./sim_tanque ../barrido_angular.mac")

df = pd.read_csv(csv_path)

# 2. Agrupar por ángulo cenital y calcular estadísticos (media y error estándar SEM)
resumen = df.groupby("Theta_deg").agg(
    N_eventos=("Fotones_Total", "count"),
    Media_Total=("Fotones_Total", "mean"),
    Std_Total=("Fotones_Total", "std"),
    Media_Izq=("Fotones_Izquierda", "mean"),
    Std_Izq=("Fotones_Izquierda", "std"),
    Media_Der=("Fotones_Derecha", "mean"),
    Std_Der=("Fotones_Derecha", "std"),
).reset_index()

resumen["Err_Total"] = resumen["Std_Total"] / np.sqrt(resumen["N_eventos"])
resumen["Err_Izq"]   = resumen["Std_Izq"]   / np.sqrt(resumen["N_eventos"])
resumen["Err_Der"]   = resumen["Std_Der"]   / np.sqrt(resumen["N_eventos"])

# 3. Imprimir tabla resumen en terminal
print("\n=== RESUMEN DE RESPUESTA ANGULAR (TANQUE 450 L + BCF-92) ===")
print(resumen[["Theta_deg", "N_eventos", "Media_Izq", "Media_Der", "Media_Total", "Err_Total"]].to_string(index=False, float_format="%.2f"))

# 4. Configurar figura con DPI de pantalla (110) y guardar PNG en alta resolución (300)
plt.rcParams.update({
    "font.size": 10,
    "axes.labelsize": 11,
    "axes.titlesize": 12,
    "legend.fontsize": 9.5,
    "xtick.labelsize": 10,
    "ytick.labelsize": 10
})

fig, ax = plt.subplots(figsize=(8.0, 4.8), dpi=110)

ax.errorbar(
    resumen["Theta_deg"], resumen["Media_Total"], yerr=resumen["Err_Total"],
    fmt="-o", color="#0b5394", linewidth=2.2, markersize=6.5,
    capsize=4, capthick=1.2, elinewidth=1.2,
    label="Total recolectado (SiPM Izq + SiPM Der)"
)

ax.errorbar(
    resumen["Theta_deg"], resumen["Media_Izq"], yerr=resumen["Err_Izq"],
    fmt="--s", color="#2e8b57", linewidth=1.4, markersize=5.5, alpha=0.85,
    capsize=3, capthick=1.0, elinewidth=1.0,
    label="Extremo Izquierdo (ID 0)"
)

ax.errorbar(
    resumen["Theta_deg"], resumen["Media_Der"], yerr=resumen["Err_Der"],
    fmt="--^", color="#cc4125", linewidth=1.4, markersize=5.5, alpha=0.85,
    capsize=3, capthick=1.0, elinewidth=1.0,
    label="Extremo Derecho (ID 1)"
)

# Dejar margen superior suficiente para que la leyenda no tape el pico de 30°
y_max = (resumen["Media_Total"] + resumen["Err_Total"]).max()
ax.set_ylim(0, y_max * 1.25)

ax.set_title("Respuesta angular del detector Cherenkov (450 L + fibra BCF-92 en U)", pad=12)
ax.set_xlabel(r"Ángulo cenital del muón $\theta$ [grados]", labelpad=8)
ax.set_ylabel("Fotones detectados promedio por muón", labelpad=8)
ax.set_xticks(resumen["Theta_deg"])
ax.grid(True, linestyle=":", alpha=0.6)
ax.legend(loc="upper right", frameon=True, facecolor="white", edgecolor="#cccccc")

plt.tight_layout()
output_img = "respuesta_angular_wls.png"
plt.savefig(output_img, dpi=300, bbox_inches="tight")
print(f"\nGráfica guardada exitosamente en: {output_img}")
plt.show()
