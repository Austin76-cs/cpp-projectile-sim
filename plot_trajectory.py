import csv
import matplotlib.pyplot as plt


def load_trajectory(filename="trajectory.csv"):
    t, x, y = [], [], []
    with open(filename, newline="") as f:
        reader = csv.DictReader(f)
        for row in reader:
            t.append(float(row["Time"]))
            x.append(float(row["PosX"]))
            y.append(float(row["PosY"]))
    return t, x, y


def main():
    _, x, y = load_trajectory()
    plt.figure(figsize=(8, 5))
    plt.plot(x, y, label="Projectile Path")
    plt.title("Projectile Trajectory")
    plt.xlabel("Downrange X (m)")
    plt.ylabel("Altitude Y (m)")
    plt.grid(True)
    plt.legend()
    plt.tight_layout()
    plt.show()


if __name__ == "__main__":
    main()

