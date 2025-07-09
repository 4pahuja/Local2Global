Add `worker.cpp` as a node to the `src` files of the `robot_localization` package<br />
- Enables IMU calibration [setting a reference datum] with the help of GPS readings (on ublox/fix)
- **Constraint:** Need to move in a straight line for the first 15-20 seconds<br />and cover a sufficient distance according to the frequency of GPS readings, their drift and accuracy.
