import argparse
import struct
import threading
import queue
import sys
import time
import random
import serial
import matplotlib.pyplot as plt
from matplotlib.widgets import Button
from matplotlib.animation import FuncAnimation

point_queue = queue.Queue()
points_x = []
points_y = []
connect_mode = True
last_point = None

fig = None
ax = None
points_plot = None
line_plot = None
button = None


def test_point_thread(queue_out: queue.Queue):
    while True:
        x_f = random.uniform(0, 314)
        y_f = random.uniform(0, 150)
        queue_out.put((x_f, y_f))
        time.sleep(1)


def setup_display():
    global fig, ax, points_plot, line_plot, button

    fig, ax = plt.subplots(figsize=(3.14, 1.5), dpi=100)
    plt.subplots_adjust(bottom=0.2)

    background_img = plt.imread("train-map.png")
    ax.imshow(background_img, extent=[0, 314, 0, 150], aspect='equal')

    ax.set_xlabel("Y (cm)")
    ax.set_ylabel("X (cm)")
    ax.set_title("TPS UART Points")
    ax.set_xlim(0, 314)
    ax.set_ylim(0, 150)
    ax.set_aspect('equal', 'box')
    ax.grid(True)
    points_plot, = ax.plot([], [], 'bo', markersize=5)
    line_plot, = ax.plot([], [], 'r-')
    button_ax = plt.axes([0.8, 0.05, 0.15, 0.075])
    button = Button(button_ax, "Unlink Previous Point")
    button.on_clicked(toggle_connect)


def uart_reader_thread(port: str, queue_out: queue.Queue):
    try:
        ser = serial.Serial(port, baudrate=115200)
    except serial.SerialException as e:
        print(f"Error: Unable to open serial port {port}: {e}", file=sys.stderr)
        sys.exit(1)

    struct_format = "<hh"
    struct_size = struct.calcsize(struct_format)
    print(f"[UART] Port opened: {port}, reading {struct_size} bytes per packet")

    while True:
        data = ser.read(struct_size)
        print(data)
        if len(data) < struct_size:
            print(f"Wrong size: {len(data)}")
            continue
        try:
            x_raw, y_raw = struct.unpack(struct_format, data)
        except struct.error:
            continue
        x_f = x_raw / 4.0
        y_f = y_raw / 4.0
        queue_out.put((x_f, y_f))


def toggle_connect(event):
    global connect_mode, button

    connect_mode = not connect_mode
    if connect_mode:
        button.label.set_text("Unlink Previous Point")
    else:
        button.label.set_text("Link Previous Point")


def update_plot(frame):
    global last_point

    updated = False
    while not point_queue.empty():
        x_f, y_f = point_queue.get()
        points_x.append(x_f)
        points_y.append(y_f)
        if connect_mode and last_point is not None:
            lx, ly = last_point
            line_plot.set_data(
                list(line_plot.get_xdata()) + [lx, x_f, None],
                list(line_plot.get_ydata()) + [ly, y_f, None]
            )
        last_point = (x_f, y_f)
        updated = True
    if updated:
        points_plot.set_data(points_x, points_y)
        fig.canvas.draw_idle()
    return points_plot, line_plot


def main():
    parser = argparse.ArgumentParser(description="Display of coordinates received over UART from the TPS system")
    parser.add_argument("port", help="Serial port", nargs='?', default=None)
    parser.add_argument("--test", action='store_true', help="Enable test mode: generate random points every second")

    args = parser.parse_args()
    uart_port = args.port
    test_mode = args.test

    setup_display()

    if test_mode:
        point_thread = threading.Thread(target=test_point_thread, args=(point_queue,), daemon=True)
    else:
        if not uart_port:
            print("Error: Serial port must be specified while not in test mode", file=sys.stderr)
            sys.exit(1)
        
        point_thread = threading.Thread(target=uart_reader_thread, args=(uart_port, point_queue), daemon=True)

    point_thread.start()

    ani = FuncAnimation(fig, update_plot, interval=100, blit=False)

    plt.show()


if __name__ == "__main__":
    main()