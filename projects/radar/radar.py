import sys, math, serial
import matplotlib.pyplot as plt

port = serial.Serial(sys.argv[1], 115200, timeout=1)   # COM5
pts = {}
fig = plt.figure()
ax = fig.add_subplot(projection="polar")
ax.set_thetamax(180)
ax.set_rmax(200)
dots, = ax.plot([], [], "o")
beam, = ax.plot([], [], "-")

while plt.fignum_exists(fig.number):
    try:
        a, d = map(int, port.readline().decode().split(","))
    except ValueError:
        continue                     # broken line, skip it
    pts[a] = d
    seen = [(math.radians(k), v) for k, v in pts.items() if v]
    dots.set_data([p[0] for p in seen], [p[1] for p in seen])
    beam.set_data([math.radians(a)] * 2, [0, 200])
    plt.pause(0.001)
