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
connect_mode = False
last_point = None
last_packet_time = None
last_status = None

fig = None
ax = None
points_plot = None
last_point_plot = None
line_plot = None
button = None
button2 = None
current_time_text = None
last_packet_text = None
status_text = None

def test_point_thread(queue_out: queue.Queue):
    global last_status
    last_status = 0
    while True:
        x_f = random.uniform(0, 314)
        y_f = random.uniform(0, 150)
        queue_out.put((x_f, y_f, 0))
        time.sleep(1)


def setup_display():
    global fig, ax, points_plot, last_point_plot, line_plot
    global button, button2, current_time_text, last_packet_text, status_text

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

    # Plots: all points in blue
    points_plot, = ax.plot([], [], 'bo', markersize=5)

    # Last point highlight in orange
    last_point_plot, = ax.plot([], [], 'o', color='orange', markersize=8)
    line_plot, = ax.plot([], [], 'r-')

    current_time_text = fig.text(
        0.885, 0.95,
        '', ha='left', va='center', fontsize=14
    )
    last_packet_text = fig.text(
        0.87, 0.92,
        '', ha='left', va='center', fontsize=14
    )
    status_text = fig.text(
        0.89, 0.89,
        '', ha='left', va='center', fontsize=14
    )

    button_ax = plt.axes([0.8, 0.10, 0.15, 0.02])
    button = Button(button_ax, "Link Previous Point")
    button.on_clicked(toggle_connect)

    button_ax2 = plt.axes([0.8, 0.05, 0.15, 0.02])
    button2 = Button(button_ax2, "Clear Points")
    button2.on_clicked(remove_points)


def uart_reader_thread(port: str, queue_out: queue.Queue):
    global last_packet_time, last_status
    try:
        ser = serial.Serial(port, baudrate=115200)
    except serial.SerialException as e:
        print(f"Error: Unable to open serial port {port}: {e}", file=sys.stderr)
        sys.exit(1)

    struct_format = "<hhh"
    struct_size = struct.calcsize(struct_format)
    print(f"[UART] Port opened: {port}, reading {struct_size} bytes per packet")

    while True:
        data = ser.read(struct_size)
        if len(data) < struct_size:
            print(f"Wrong size: {len(data)} ({data})")
            continue
        try:
            x_raw, y_raw, status = struct.unpack(struct_format, data)
        except struct.error:
            print(f"Error unpacking: {data}")
            continue
        if status > 1 or status < 0:
            status = 0
        last_packet_time = time.strftime('%H:%M:%S')
        last_status = status
        x_f = x_raw / 100.0
        y_f = y_raw / 100.0
        print(f"X: {x_f} | Y: {y_f} | Status: {status}")

        # If we are not lost
        if status == 0:
            queue_out.put((y_f, x_f, status))


def toggle_connect(event):
    global connect_mode, button
    connect_mode = not connect_mode
    button.label.set_text("Unlink Previous Point" if connect_mode else "Link Previous Point")


def remove_points(event):
    global points_x, points_y, last_point
    points_x.clear()
    points_y.clear()
    last_point = None
    points_plot.set_data([], [])
    last_point_plot.set_data([], [])
    line_plot.set_data([], [])
    fig.canvas.draw_idle()


def update_plot(frame):
    global last_point, last_packet_time, last_status

    current_time_text.set_text(f"Current: {time.strftime('%H:%M:%S')}")
    last_packet_text.set_text(f"Last UART: {last_packet_time}" if last_packet_time else "Last UART: --:--:--")
    status_str = 'FOUND' if last_status == 0 else ('LOST' if last_status == 1 else '--')
    status_text.set_text(f"Status: {status_str}")

    updated = False
    while not point_queue.empty():
        x_f, y_f, _ = point_queue.get()
        points_x.append(x_f)
        points_y.append(y_f)
        if connect_mode and last_point is not None:
            lx, ly = last_point
            xs = list(line_plot.get_xdata()) + [lx, x_f, None]
            ys = list(line_plot.get_ydata()) + [ly, y_f, None]
            line_plot.set_data(xs, ys)
        last_point = (x_f, y_f)
        updated = True

    if updated:
        points_plot.set_data(points_x, points_y)
        
        # highlight only the last point
        if last_point:
            last_point_plot.set_data([last_point[0]], [last_point[1]])
        fig.canvas.draw_idle()

    return points_plot, last_point_plot, line_plot, current_time_text, last_packet_text, status_text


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

    manager = plt.get_current_fig_manager()
    manager.full_screen_toggle()
    plt.show()

if __name__ == "__main__":
    main()
