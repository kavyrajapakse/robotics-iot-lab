#!/usr/bin/env python3
"""
Flix Gazebo Simulator — Full 4-Axis Automated Flight Demo (pyflix / MAVLink)

Demonstrates Throttle (Takeoff/Low Hover), Roll, Pitch, 360° Yaw Spin,
and Closed-Loop Soft Landing (descends gently until `flix.landed == True`).

Run while `make simulator` is active in WSL2 Ubuntu 22.04
(close QGroundControl first so UDP port 14550 is free):

    python3 /mnt/c/robotics/robotics-iot-lab/flix-experiments/01_auto_flight_demo.py
"""

import math
import os
import sys
import time

# Allow importing pyflix directly from ~/robotics/flix/tools
sys.path.insert(0, os.path.expanduser("~/robotics/flix/tools"))
from pyflix import Flix

HOVER_THRUST = 0.538  # Steady ~1 m hover after takeoff


def hold_attitude(
    flix: Flix,
    label: str,
    roll_deg: float,
    pitch_deg: float,
    yaw_rad: float,
    thrust: float,
    duration: float,
):
    """Send smooth attitude + thrust commands at 20 Hz and print live telemetry."""
    roll_rad = math.radians(roll_deg)
    pitch_rad = math.radians(pitch_deg)
    start = time.time()
    last_print = 0.0

    while time.time() - start < duration:
        flix.set_attitude([roll_rad, pitch_rad, yaw_rad], thrust)
        now = time.time()
        if now - last_print >= 0.4:
            r, p, y = [math.degrees(a) for a in flix.attitude_euler]
            print(
                f"[{label:<10}] Tgt(R:{roll_deg:+5.1f}°, P:{pitch_deg:+5.1f}°) | "
                f"Act(R:{r:+5.1f}°, P:{p:+5.1f}°, Y:{y:+6.1f}°) | Thr:{thrust:.3f}"
            )
            last_print = now
        time.sleep(0.05)


def yaw_spin(flix: Flix, start_yaw_rad: float, degrees: float, thrust: float, duration: float):
    """Smoothly spin (yaw) the drone 360 degrees in place."""
    start = time.time()
    last_print = 0.0
    total_rad = math.radians(degrees)

    while True:
        elapsed = time.time() - start
        if elapsed >= duration:
            break
        progress = elapsed / duration
        target_yaw = start_yaw_rad + total_rad * progress
        flix.set_attitude([0.0, 0.0, target_yaw], thrust)

        now = time.time()
        if now - last_print >= 0.4:
            r, p, y = [math.degrees(a) for a in flix.attitude_euler]
            print(
                f"[YAW SPIN  ] {progress * 100:5.1f}% complete        | "
                f"Act(R:{r:+5.1f}°, P:{p:+5.1f}°, Y:{y:+6.1f}°) | Thr:{thrust:.3f}"
            )
            last_print = now
        time.sleep(0.05)


def soft_land(flix: Flix, yaw_rad: float, descent_thrust: float = 0.498, max_seconds: float = 10.0):
    """Descend gently until Flix reports `landed == True`, never cutting motors mid-air."""
    start = time.time()
    last_print = 0.0

    while time.time() - start < max_seconds:
        flix.set_attitude([0.0, 0.0, yaw_rad], descent_thrust)
        now = time.time()
        if now - last_print >= 0.4:
            r, p, y = [math.degrees(a) for a in flix.attitude_euler]
            print(
                f"[LANDING   ] Landed:{str(flix.landed):<5}            | "
                f"Act(R:{r:+5.1f}°, P:{p:+5.1f}°, Y:{y:+6.1f}°) | Thr:{descent_thrust:.3f}"
            )
            last_print = now
        if flix.landed and (time.time() - start) > 0.6:
            print(">>> Touchdown detected (landed=True)!")
            break
        time.sleep(0.05)


def main():
    print("=== Connecting to Flix simulator via MAVLink (pyflix) ===")
    flix = Flix()
    print(f"Connected: {flix.connected} | Mode: {flix.mode} | Armed: {flix.armed}")

    yaw = flix.attitude_euler[2]

    try:
        print("\n>>> Switching to AUTO mode & arming...")
        flix.set_mode("AUTO")
        flix.set_armed(True)
        time.sleep(0.5)

        # 1. Clear ~1.0 m takeoff right into the center of the camera + smooth settle
        hold_attitude(flix, "TAKEOFF", 0.0, 0.0, yaw, thrust=0.650, duration=0.75)
        hold_attitude(flix, "SETTLE", 0.0, 0.0, yaw, thrust=0.490, duration=0.45)

        # 2. Steady low hover right in front of the camera
        hold_attitude(flix, "HOVER", 0.0, 0.0, yaw, thrust=HOVER_THRUST, duration=1.8)

        # 3. Tight symmetrical Roll Right -> Back (stays centered in frame!)
        hold_attitude(flix, "ROLL RIGHT", 4.0, 0.0, yaw, thrust=HOVER_THRUST, duration=0.55)
        hold_attitude(flix, "ROLL BACK", -4.0, 0.0, yaw, thrust=HOVER_THRUST, duration=0.55)
        hold_attitude(flix, "HOVER", 0.0, 0.0, yaw, thrust=HOVER_THRUST, duration=0.8)

        # 4. Tight symmetrical Pitch Forward -> Back (stays centered in frame!)
        hold_attitude(flix, "PITCH FWD", 0.0, 4.0, yaw, thrust=HOVER_THRUST, duration=0.55)
        hold_attitude(flix, "PITCH BACK", 0.0, -4.0, yaw, thrust=HOVER_THRUST, duration=0.55)
        hold_attitude(flix, "HOVER", 0.0, 0.0, yaw, thrust=HOVER_THRUST, duration=0.8)

        # 5. Smooth 360-degree Yaw Spin in place!
        yaw_spin(flix, yaw, degrees=360.0, thrust=HOVER_THRUST, duration=2.8)
        hold_attitude(flix, "HOVER", 0.0, 0.0, yaw, thrust=HOVER_THRUST, duration=0.8)

        # 6. Closed-loop soft landing (glides gently until touching the floor!)
        soft_land(flix, yaw, descent_thrust=0.515, max_seconds=10.0)

        print("\n>>> Flight complete! Disarming...")
    finally:
        flix.set_attitude([0.0, 0.0, yaw], 0.0)
        flix.set_armed(False)
        print("Disarmed safely.")


if __name__ == "__main__":
    main()
