# Long-Range Remote Controller for Drones

![Photo of the remote controller over a green background - front view.](https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-1.jpg)

![Photo of the remote controller over a green background - back view.](https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-2.jpg)

*I've recently posted a tutorial about this project on YouTube. You can watch it [here](https://www.youtube.com/@lucasfernandochannel).*

An open-source, general-purpose long-range remote controller built with Arduino® UNO™ Q and ExpressLRS.

This project is a custom-built remote controller designed to provide a flexible and reliable interface for controlling drones and other remotely operated systems.

It features two joysticks, two rotary potentiometers, and five programmable push buttons, allowing you to customize the controls according to your needs.

The communication system relies on **ExpressLRS**, an open-source radio control system designed for long-range communication, low latency, and high performance.

The entire project is open-source, including the electronics schematics, source code, and 3D-printable enclosure.

<div style="display: flex; flex-wrap: wrap;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-3.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-4.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-5.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-6.jpg" width="400" height="250" style="margin: 10px;">
</div>

## Features

- **Long-range communication:** Uses [ExpressLRS](https://www.expresslrs.org/) for reliable wireless communication with a compatible receiver.
- **Dual joysticks:** Two analog joysticks provide four independent control axes.
- **Additional controls:** Two rotary potentiometers and five programmable push buttons.
- **OLED display:** A 1.5-inch OLED display provides a visual interface for the controller.
- **Arduino-powered:** Built around the [Arduino UNO Q](https://www.arduino.cc/product-uno-q/), providing processing capabilities for future extensions.
- **Rechargeable power system:** Powered by four 18650 lithium-ion batteries.
- **Custom 3D-printed enclosure:** A compact enclosure designed specifically for this hardware.
- **Open-source:** Schematics, firmware, and 3D models are available in this repository.

## Hardware and Components

The following components are required to build the remote controller.

| Component | Quantity |
|---|---:|
| [Joysticks (5kΩ)](https://s.click.aliexpress.com/e/_c4MnPjIs) | 2 |
| [Potentiometers](https://s.click.aliexpress.com/e/_c4ULlMgs) (5kΩ, 3 pin) | 2 |
| [Push buttons](https://s.click.aliexpress.com/e/_c3ZbExVm) (6x6x5mm) | 5 |
| [Power switch](https://s.click.aliexpress.com/e/_c3dPkjn2) (handle length 6mm) | 1 |
| [LEDs](https://s.click.aliexpress.com/e/_c31j4F1q) (3mm) | 3 |
| [Resistors](https://s.click.aliexpress.com/e/_c3QZ0sI8) (2kΩ) | 4 |
| [Step-down converter](https://s.click.aliexpress.com/e/_c43mAjcM) (LM2596) | 1 |
| [OLED I2C display](https://s.click.aliexpress.com/e/_c3BjfoKk) (1.5", 128x128) | 1 |
| [4-cell battery holder](https://s.click.aliexpress.com/e/_c43nEtxS) (Li-Ion 18650) | 1 |
| [Screw shield for Arduino UNO](https://s.click.aliexpress.com/e/_c4rMVE9E) | 1 |
| [AION NANO TX](https://s.click.aliexpress.com/e/_c3cQp86M) | 1 |
| [Arduino UNO Q](https://s.click.aliexpress.com/e/_c40RglWu) (4GB RAM) | 1 |
| [Screws](https://s.click.aliexpress.com/e/_c3xzBeZ2) (M2.5 x 4mm) | 34 |
| [Fast-curing glue](https://s.click.aliexpress.com/e/_c31QEqI4) | As required |
| [Wires](https://s.click.aliexpress.com/e/_c2IXFXs8) (24AWG) | As required |
| Batteries (Li-Ion 18650) | 4 |
| 3D-printed parts | As required |

I've also built a simple receiver to test the remote controller. Here are the materials you'll need:

| Component | Quantity |
|---|---:|
| [Arduino UNO Q](https://s.click.aliexpress.com/e/_c40RglWu) (4GB RAM) | 1 |
| [AION NANO RX](https://s.click.aliexpress.com/e/_c3cQp86M) | 1 |
| [Wires](https://s.click.aliexpress.com/e/_c2IXFXs8) (24AWG) | As required |

<div style="display: flex; flex-wrap: wrap;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-7.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-8.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-9.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-10.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-11.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-12.png" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-13.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-14.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-15.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-16.jpg" width="400" height="250" style="margin: 10px;">
</div>

**Notes:**
- The Arduino UNO Q 2GB RAM version should also work for this project.
- The batteries must be connected in series.
- Make sure to use compatible components and check their electrical specifications before assembly.

> [!IMPORTANT]
> Some links may be affiliate links. If you purchase a product or service with the links that I provide, I may receive a small commission. There is no additional charge to you, and I appreciate your support of my work.

## Sponsorship and Acknowledgments

This project was made possible with the support of **Arduino**, which sponsored this project and provided the Arduino® UNO™ Q used in its development.

![Arduino's official website.](https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-58.png)

![Arduino's page about the Arduino UNO Q.](https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-59.png)

I've been using Arduino products in many of my projects over the years, and some of you might remember my 24-part series, Arduino for Beginners.

I'm grateful to Arduino for supporting this project and helping me bring this custom remote controller to life.

Learn more about Arduino and its products [here](https://www.arduino.cc/).

> [!NOTE]
> Qualcomm branded products are products of Qualcomm Technologies, Inc. and/or its subsidiaries.

## Project Structure

The repository contains the resources required to build and test the remote controller.

- **3D Models:** Files required to print the enclosure and its mechanical components.
- **Code:** Arduino sketches for the controller and receiver, including individual hardware test programs.
- **Schematics:** Wiring diagrams showing how to connect the electronic components.

Refer to the corresponding directories in this repository to access the files.

## Assembly Instructions

### Wiring the Electronics

Start by gathering all the components listed in the bill of materials.

Follow the wiring schematics provided in this repository to connect the joysticks, potentiometers, push buttons, LEDs, OLED display, battery system, and radio transmitter.

Solder the necessary connections and make sure everything is properly insulated and secured.

![Schematics - remote controller.](https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/schematics-tx.png)

**Important: Battery Configuration**

The controller uses four 18650 lithium-ion cells connected in series.

When fully charged, the battery pack provides approximately **16.8V DC**.

The Arduino UNO Q accepts an input voltage between 7V and 24V DC through its VIN pin, so it can be powered directly from the battery pack.

However, the AION NANO transmitter operates with an input voltage between 6V and 8.4V. Connecting it directly to the battery pack will exceed its maximum operating voltage and may permanently damage the module.

To solve this problem, an LM2596 step-down converter is used.

Connect the battery pack to the converter and adjust its output voltage to approximately **7.5V** using the built-in potentiometer.

**Make sure to adjust and measure the output voltage before connecting the Arduino and transmitter or powering up the system.**

Always verify the polarity and voltage of the connections before applying power.

![Remote controller connections - part 1.](https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-17.jpg)

![Remote controller connections - part 2.](https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-18.jpg)

![Receiver connections.](https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-19.jpg)

### 3D Printing

Download the 3D models from the repository and print all the enclosure components.

You can use your preferred 3D printer and slicer settings, provided that the printed parts have sufficient strength and dimensional accuracy.

Once the printing process is complete, prepare the enclosure and install the electronics.

Some components may require screws or fast-curing glue to secure them in place.

Follow the assembly arrangement shown in the project files and reference images.

<div style="display: flex; flex-wrap: wrap;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-20.png" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-21.png" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-22.png" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-23.png" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-24.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-25.jpg" width="400" height="250" style="margin: 10px;">
</div>

### Final Assembly

After installing all the electronic components, secure the boards, wires, display, joysticks, and buttons inside the enclosure.

Make sure no wires are pinched or exposed to moving parts.

Before closing the enclosure, double-check all connections and verify that the battery pack and voltage converter are working correctly.

Your remote controller should now be ready for testing.

<div style="display: flex; flex-wrap: wrap;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-26.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-27.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-28.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-29.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-30.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-31.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-32.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-33.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-34.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-35.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-36.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-37.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-38.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-39.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-40.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-41.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-42.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-43.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-44.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-45.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-46.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-47.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-48.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-49.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-50.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-51.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-52.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-53.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-54.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-55.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-56.jpg" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-57.jpg" width="400" height="250" style="margin: 10px;">
</div>

## Testing the Controller

The repository includes individual test sketches to verify that each component is working correctly.

These programs are located in the `Code` directory.

### Requirements

Before uploading the test sketches, make sure you have:

- [x] [Arduino IDE](https://www.arduino.cc/en/software) installed.
- [x] Arduino UNO Q board support package installed.
- [x] All required libraries installed.
- [x] A USB connection to your Arduino UNO Q.

Select the correct board and port in the Arduino IDE before uploading each sketch.

### 1. OLED Display

Upload the display test sketch to verify that the OLED screen is working correctly.

If everything is connected properly, the display should initialize and show the test information.

### 2. LEDs

Upload the LED test sketch to check whether all three LEDs are working correctly.

### 3. Push Buttons

Upload the button test sketch to verify that all five push buttons are being detected.

### 4. Joysticks and Potentiometers

Upload the corresponding test sketch to check the analog inputs.

Move both joysticks and rotate the potentiometers to verify that their values are being read correctly.

### 5. ExpressLRS Transmitter and Receiver

The final test verifies communication between the AION NANO transmitter and a compatible receiver.

For this test, you'll need a second Arduino UNO Q connected to an AION NANO receiver.

Follow the receiver wiring schematic included in this repository.

![Schematics - receiver.](https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/schematics-rx.png)

**Transmitter Configuration**

Before uploading the transmitter and receiver test sketches, configure the AION NANO transmitter according to the settings below.

- Package rate - 100 Full
- Telem ratio - 1:8
- Switch mode - 12Ch Mi
- TX power - Max power (10mW)

**Wi-Fi Configuration and Binding**

Both modules support Wi-Fi configuration.

Access the Wi-Fi network of the transmitter and receiver and configure the same binding phrase on both devices.

The binding phrase must match exactly so that the two modules can identify each other and establish a connection.

<div style="display: flex; flex-wrap: wrap;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-60.png" width="400" height="250" style="margin: 10px;">
    <img src="https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-61.png" width="400" height="250" style="margin: 10px;">
</div>

The receiver typically enters Wi-Fi mode automatically if no connection has been established within approximately 60 seconds after powering up.

You can identify this mode by observing the built-in LED, which blinks rapidly.

Once both modules are configured, upload the appropriate test sketches and complete the binding process.

After binding, verify that the receiver responds correctly to the controller's inputs.

> [!IMPORTANT]
> To access the Binding Page, access the page stored inside the TX and RX (modules).
> Go to Wi-Fi mode, connect to either ExpressLRS TX or ExpressLRS RX networks, type the password expresslrs, and visit the page http://10.0.0.1

## Power System Considerations

The power system is an important part of this project.

Here is a summary of the main electrical specifications:

| Component | Input Voltage |
|---|---:|
| Battery pack (4S Li-Ion) | 16.8V fully charged |
| Arduino UNO Q (VIN) | 7–24V DC |
| AION NANO TX | 6–8.4V DC |
| LM2596 output | Approximately 7.5V |

Always verify the input voltage requirements of your components before connecting them.

The LM2596 converter must be adjusted before connecting the transmitter. Applying an excessive voltage can permanently damage the electronics.

Also, use a properly rated 4S lithium-ion battery protection and charging solution. Never charge individual cells or the complete battery pack using an incompatible charger.

## Future Development

This remote controller is part of a larger project: an AI-powered drone built around the Arduino UNO Q.

The idea is to develop a drone capable of running custom AI models while using this remote controller as its primary manual control interface.

The next stage of the project will focus on the drone itself, including its electronics, flight controller, and onboard AI capabilities.

More details and demonstrations will be shared in future updates.

![Drone and remote controller side by side.](https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-65.jpg)

![Close view of the drone and remote controller side by side.](https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-66.jpg)

![Close view of the Arduino UNO Q on top of the drone.](https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-67.jpg)

![Drone by itself.](https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-68.jpg)

![Front view of the remote controller on top of a tree.](https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-62.jpg)

![Back view of the remote controller on top of a tree.](https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-63.jpg)

## Safety Disclaimer

This project is provided for educational and experimental purposes.

Building and operating drones involves electrical, mechanical, and operational risks.

Before using this controller with an actual drone:

- Verify all wiring and electrical connections.
- Check the battery voltage and polarity.
- Test the radio link and receiver behavior.
- Implement and verify appropriate failsafe mechanisms.
- Test the system without propellers installed before attempting flight.
- Follow local drone regulations and applicable safety guidelines.

You are responsible for ensuring that your implementation is safe before operating any aircraft or other equipment.

![A hand holding the remote controller.](https://github.com/lucasfernandoprojects/remote-controller-for-drones/blob/main/photos/photo-64.jpg)

## License

This project is open-source. You are welcome to explore the files, build your own controller, modify the designs, and use the project as a starting point for your own creations.

Please refer to the license file in this repository for the applicable licensing terms.

If you build your own version, feel free to share your results and improvements.
