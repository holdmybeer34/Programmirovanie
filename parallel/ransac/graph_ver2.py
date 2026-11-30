import matplotlib.pyplot as plt
import numpy as np


def plot_line(ax, a, b, c_val, width, height, **kwargs):
    """Универсальная отрисовка прямой Ax + By + C = 0 (включая вертикальные)."""
    if abs(b) > 1e-9:
        x = np.array([0.0, width])
        y = -(a * x + c_val) / b
    else:
        x_val = -c_val / a
        x = np.array([x_val, x_val])
        y = np.array([0.0, height])
    ax.plot(x, y, **kwargs)


def subsample(pts, max_points):
    """Берёт равномерную выборку точек, чтобы график не превращался в кашу."""
    if len(pts) <= max_points:
        return pts
    idx = np.linspace(0, len(pts) - 1, max_points, dtype=int)
    return pts[idx]


def draw_scene(
    line_file="./data/line_points.txt",
    noise_file="./data/noise_points.txt",
    result_file="./data/result_line.txt",
):
    # 1. Читаем метаданные
    with open(line_file, "r", encoding="utf-8") as f:
        header = f.readline().strip().lstrip("#").split()
        width, height, deviation, a, b, c = map(float, header)

    # 2. Загружаем точки
    good_pts = np.loadtxt(line_file, comments="#")
    noise_pts = np.loadtxt(noise_file)

    if good_pts.ndim == 1 and good_pts.size > 0:
        good_pts = good_pts.reshape(1, -1)
    if noise_pts.ndim == 1 and noise_pts.size > 0:
        noise_pts = noise_pts.reshape(1, -1)

    # 3. Читаем результат RANSAC
    with open(result_file, "r", encoding="utf-8") as f:
        inliers_count = int(f.readline().strip().lstrip("#").strip())
        a_res, b_res, c_res = map(float, f.readline().strip().split())

    # 4. Находим все точки, попавшие в найденную прямую
    parts = [arr for arr in (good_pts, noise_pts) if arr.size > 0]
    all_pts = np.vstack(parts) if parts else np.empty((0, 2))
    if all_pts.size > 0:
        norm = np.hypot(a_res, b_res)
        distances = np.abs(a_res * all_pts[:, 0] + b_res * all_pts[:, 1] + c_res) / norm
        found_pts = all_pts[distances <= deviation]
    else:
        found_pts = np.empty((0, 2))

    # Для общего плана оставляем не более 2500 точек шума и 400 точек линии,
    # чтобы сохранялась читаемая структура без слипания в сплошную линию
    noise_view = subsample(noise_pts, 2500)
    good_view = subsample(good_pts, 400)
    found_view = subsample(found_pts, 400)

    # 5. Создаём 2 графика: слева — общий вид, справа — крупный план
    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(15, 6.5))

    # --- ЛЕВЫЙ ГРАФИК: ОБЩИЙ ВИД ---
    ax1.set_xlim(0, width)
    ax1.set_ylim(0, height)
    ax1.set_aspect("equal", adjustable="box")
    ax1.grid(True, linestyle=":", alpha=0.45)

    if noise_view.size > 0:
        ax1.scatter(
            noise_view[:, 0], noise_view[:, 1],
            c="#7f8c8d", marker="x", s=10, linewidths=0.6, alpha=0.45,
            label=f"Шум (показано {len(noise_view)} из {len(noise_pts)})"
        )
    if good_view.size > 0:
        ax1.scatter(
            good_view[:, 0], good_view[:, 1],
            facecolors="none", edgecolors="#27ae60", s=24, linewidths=0.9, alpha=0.8,
            label=f"Точки линии (показано {len(good_view)} из {len(good_pts)})"
        )
    if found_view.size > 0:
        ax1.scatter(
            found_view[:, 0], found_view[:, 1],
            c="#e74c3c", marker=".", s=14, alpha=0.9,
            label=f"Найдено RANSAC ({len(found_pts)})"
        )

    plot_line(ax1, a, b, c, width, height, color="#27ae60", linewidth=2.0, linestyle="--", label="Таргетная прямая")
    plot_line(ax1, a_res, b_res, c_res, width, height, color="#e74c3c", linewidth=1.8, label=f"RANSAC ({inliers_count} инлайеров)")

    ax1.set_title("Общий вид сцены")
    ax1.set_xlabel("X")
    ax1.set_ylabel("Y")
    ax1.legend(loc="upper left", fontsize=8.5, framealpha=0.92)

    # --- ПРАВЫЙ ГРАФИК: КРУПНЫЙ ПЛАН (ВСЕ ТОЧКИ БЕЗ ПРОРЕЖИВАНИЯ) ---
    if good_pts.size > 0:
        cx, cy = np.median(good_pts, axis=0)
    else:
        cx, cy = width / 2, height / 2

    zoom_radius = max(deviation * 5.5, 140.0)
    ax2.set_xlim(max(0, cx - zoom_radius), min(width, cx + zoom_radius))
    ax2.set_ylim(max(0, cy - zoom_radius), min(height, cy + zoom_radius))
    ax2.set_aspect("equal", adjustable="box")
    ax2.grid(True, linestyle=":", alpha=0.45)

    if noise_pts.size > 0:
        ax2.scatter(noise_pts[:, 0], noise_pts[:, 1], c="#7f8c8d", marker="x", s=22, linewidths=0.8, alpha=0.55, label="Шум")
    if good_pts.size > 0:
        ax2.scatter(good_pts[:, 0], good_pts[:, 1], facecolors="none", edgecolors="#27ae60", s=45, linewidths=1.1, label="Точки линии")
    if found_pts.size > 0:
        ax2.scatter(found_pts[:, 0], found_pts[:, 1], c="#e74c3c", s=16, alpha=0.9, label="Найдено RANSAC")

    plot_line(ax2, a, b, c, width, height, color="#27ae60", linewidth=2.0, linestyle="--")
    plot_line(ax2, a, b, c - deviation, width, height, color="black", linestyle=":", linewidth=1.1, label=f"Коридор (±{deviation})")
    plot_line(ax2, a, b, c + deviation, width, height, color="black", linestyle=":", linewidth=1.1)
    plot_line(ax2, a_res, b_res, c_res, width, height, color="#e74c3c", linewidth=1.8)

    ax2.set_title("Увеличенный фрагмент коридора")
    ax2.set_xlabel("X")
    ax2.set_ylabel("Y")

    plt.tight_layout()
    plt.savefig("scene_preview.png", dpi=180)
    plt.show()


if __name__ == "__main__":
    draw_scene()