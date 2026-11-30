import matplotlib.pyplot as plt
import numpy as np


def plot_line(ax, a, b, c_val, width, height, **kwargs):
    """Универсальная отрисовка прямой Ax + By + C = 0 (включая вертикальные)."""
    if abs(b) > 0:
        x = np.array([0.0, width])
        y = -(a * x + c_val) / b
    else:
        x_val = -c_val / a
        x = np.array([x_val, x_val])
        y = np.array([0.0, height])
    ax.plot(x, y, **kwargs)


def draw_scene(
    line_file="./data/line_points.txt",
    noise_file="./data/noise_points.txt",
    result_file="./data/result_line.txt",
):
    # 1. Читаем первую строку с метаданными: # width height deviation a b c
    with open(line_file, "r", encoding="utf-8") as f:
        header = f.readline().strip().lstrip("#").split()
        width, height, deviation, a, b, c = map(float, header)

    # 2. Загружаем массивы точек
    good_pts = np.loadtxt(line_file, comments="#")
    noise_pts = np.loadtxt(noise_file)

    if good_pts.ndim == 1 and good_pts.size > 0:
        good_pts = good_pts.reshape(1, -1)
    if noise_pts.ndim == 1 and noise_pts.size > 0:
        noise_pts = noise_pts.reshape(1, -1)

    # 3. Читаем результат RANSAC: # inliers \n a_res b_res c_res
    with open(result_file, "r", encoding="utf-8") as f:
        inliers_count = int(f.readline().strip().lstrip("#").strip())
        a_res, b_res, c_res = map(float, f.readline().strip().split())

    # 4. Находим все точки, попавшие в найденную RANSAC-прямую (±deviation)
    parts = [arr for arr in (good_pts, noise_pts) if arr.size > 0]
    all_pts = np.vstack(parts) if parts else np.empty((0, 2))
    if all_pts.size > 0:
        norm = np.hypot(a_res, b_res)
        distances = np.abs(a_res * all_pts[:, 0] + b_res * all_pts[:, 1] + c_res) / norm
        found_pts = all_pts[distances <= deviation]
    else:
        found_pts = np.empty((0, 2))

    # 5. Настраиваем плоскость
    fig, ax = plt.subplots(figsize=(9, 7))
    ax.set_xlim(0, width)
    ax.set_ylim(0, height)
    ax.set_aspect("equal", adjustable="box")
    ax.grid(True, linestyle=":", alpha=0.6)

    # 6. Отрисовка точек
    if noise_pts.size > 0:
        ax.scatter(noise_pts[:, 0], noise_pts[:, 1], c="gray", s=5, alpha=0.65,
                   label=f"Шум ({len(noise_pts)})")

    # Инлаеры таргетной прямой
    if good_pts.size > 0:
        ax.scatter(good_pts[:, 0], good_pts[:, 1], c="green", s=5, alpha=0.65,
                   label=f"Точки линии ({len(good_pts)})")

    # Найденные инлаеры
    if found_pts.size > 0:
       ax.scatter(found_pts[:, 0], found_pts[:, 1], c="red", s=5, alpha=0.65, zorder=3,
                  label=f"Найдено RANSAC ({len(found_pts)})")

    # Таргетная прямая
    plot_line(ax, a, b, c, width, height, color="green", linewidth=2.2, label="Таргетная прямая")

    # Корридор разброса инлаеров
    plot_line(ax, a, b, c - deviation, width, height, color="black", linestyle="--", linewidth=1.2,
              label=f"Область разброса (±{deviation})")
    plot_line(ax, a, b, c + deviation, width, height, color="black", linestyle="--", linewidth=1.2)

    # Найденная прямая
    plot_line(ax, a_res, b_res, c_res, width, height, color="red", linewidth=2.0, zorder=4,
              label=f"Найденная прямая RANSAC (инлайеров: {inliers_count})")

    ax.set_title("Это просто охуенно)))")
    ax.set_xlabel("X")
    ax.set_ylabel("Y")
    ax.legend(loc="upper left")

    plt.tight_layout()
    plt.savefig("scene_preview.png", dpi=150)
    plt.show()


if __name__ == "__main__":
    draw_scene()