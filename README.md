# Cyber Physical Systems, CA 1
In this assignment, we were supposed to implement communication protocols on microcontroller, namely I2C, USART and I2CMux which will be explained in detail in the upcoming sections of this markdown. We have `Esp8266` as our microcontroller, `VL530X` as a sensor, and `USB` as our hard disk. These are entities which played role in the afformentioned algorithms.

---

# I2C
Four different pins are present in this schema:
- VDD
- GND
- SCL
- SDA

`SCL` has the duty of connecting microcontroller's clock with the sensor, so as to make synchronous data transmission possible. `SDA` is the medium over which original data is transmitted. The procedure through which, this algorithm works is as follows:

1. Microcontroller should indicate what sensor it wishes to communicate. Specifically in this assignment, *0x29* is the address of VL530X. 
2. Upon seeing its own address, VL530X figures out that it's been called for data transmission and therefore, sends an acknowledgment bit over SDA.
3. From this point, VL530X can send data over SDA and Esp8266 is ready to read

## Implementation Design
The `read()` and `write(Byte byte)` functions are our API to interact with the protocol. When `write()` is called, we store the data inside a buffer until the proper time to transmit data which depends on our state. So we need an state machine which is handled in `run()` function. Here are the states that we have in our state machine on VL530X side:

- ReceivingAddressBits : In this state, we listen on sda to recieve the address which microcontroller wants to communicate with. Once the address is received, we change our state to SendAck
- SendAck : This is where we have been called for data transmission and we need to acknowledge this by sending an ACK bit over SDA
- SendingDataBits : If any data is pushed into the buffer on a `write()` call, we pop it here and transmit it to the receiver.

On microprocessor side, the process is pretty the same for `read()` and `write()`. The difference lies in state machine where we have some other states:

- SendingAddressBits : When sensor waits for its address, we send the wanted sensor's address in this state.
- WaitingForAck : Once we have sent the address, we should wait for the sensor to respond. Upon receiving the respond, we can expect original data next.
- ReceivingDataBits : The phase during which we receive data from sensor.

## Sketch and Results
The provided main.cpp file in project was already configured to satisfy the connections of pins. By completing the `init()` and `loop()` functions in sketches, we tested the performance of the algorithm. 

On microcontroller side, in the init function, we initialize the address of the sensor:

```cpp
node()->i2c.init(0x29);
```
The initial state of the microcontroller is `SendingAddressBits` which leads to triggering the VL530X. Then using a uniform distribution, we generate a two-byte value:

```cpp
static std::mt19937 rng{std::random_device{}()};
static std::uniform_int_distribution<std::uint16_t> dis (0,4000);
```
Then the high and low bytes and the checksum is sent using `write()` api of the implemented I2C and received on the microcontroller side. The following figure illustrates correct receipt of transmitted data:

![I2COutput](assets/I2C_output.png)

## Questions
### 1. What problem occurs if multiple sensors with identical addresses are connected to the same I2C bus?

In a bus-based protocol such as I2C, multiple devices share the same SDA and SCL lines. For communication to work correctly, each slave device must have a unique address.

If two or more sensors with identical addresses are connected to the same bus, the microcontroller can no longer determine which sensor should respond to a request. When the master transmits that address on the bus, all sensors with the matching address assume they are being addressed and may respond simultaneously.

As a result:

- Multiple devices may acknowledge the same address at the same time.
- Several sensors may try to write data onto the SDA line simultaneously.
- If their transmitted data differs, the resulting signal on the bus becomes invalid or unpredictable.
- Even if the data temporarily matches, the microcontroller still cannot identify which sensor produced the response.

This creates address collisions and bus contention problems.

---

### 2. Mention four simplifications of this I2C implementation compared to the real protocol


1. Simplified Start and Stop Conditions

    In real I2C communication, transactions begin and end using precise electrical conditions on SDA and SCL called:

    - Start Condition
    - Stop Condition

    In this project, communication flow is mostly controlled using software state machines rather than exact electrical transitions on the bus lines.


2. Simplified ACK/NACK Handling

    Real I2C uses an ACK or NACK bit after every transmitted byte to confirm successful reception.

    In this simplified implementation:

    - ACK is mainly used for address confirmation
    - Full byte-by-byte acknowledgement handling is not implemented

    Therefore, the protocol behavior is simpler than real hardware communication.


3. No Multi-Master Arbitration

    Real I2C supports multiple masters sharing the same bus. To avoid collisions, the protocol includes arbitration and bus ownership mechanisms.

    In this simulation:

    - Only a single master is assumed
    - Bus arbitration is not implemented

    As a result, multi-master conflicts are not handled.

4. Simplified Electrical Model

    Real I2C uses open-drain/open-collector signaling with pull-up resistors.

    In this project:

    - Electrical behavior is abstracted away
    - Communication is modeled mostly through software logic

    Therefore, low-level electrical characteristics are not fully simulated.

### 3. Explain the roles of `ByteVector`, `ByteStream`, and `getByte`

In this project, sensor values are larger than a single byte. For example, the generated VL530X sensor value ranges from 0 to 4000, which cannot fit into an 8-bit byte.

Therefore, larger values must be split into multiple bytes during transmission and reconstructed on the receiver side.

* `getByte`

    The `getByte` function extracts a specific byte from a multi-byte value.

    For example, a `uint16_t` value can be divided into:

    - High byte
    - Low byte

    These bytes can then be transmitted separately over the communication protocol.


* `ByteVector`

    `ByteVector` is a helper container used to store multiple bytes belonging to a larger value.

    It simplifies:

    - Splitting multi-byte values into transferable bytes
    - Managing byte sequences during communication

    In the sensor implementation, this concept is used when converting a 16-bit sensor value into two separate bytes before transmission.


* `ByteStream`

    `ByteStream` performs the opposite operation of `ByteVector`.

    It collects incoming bytes and reconstructs the original multi-byte value.

    In the microcontroller sketch:

    1. Two bytes are received separately
    2. Both bytes are inserted into a `ByteStream`
    3. Once enough bytes are available, the original `uint16_t` value is reconstructed

    The implementation internally shifts and combines bytes to rebuild the original data value.



# USART
In this protocol, entities are Esp8266 and USB. We have 4 different pins here:

- VDD
- GND
- TX
- RX

On perspective of microcontroller, `TX` is the transmission line and the `RX` is receiving line and for the USB, vice versa.

Unlike I2C, the state machines are identical. The states include : 

* Idle : We wait until the line gets LOW which is sign of starting a new data frame. Once we see this signal, we change our state to ReceivingDataBits.
* ReceivingDataBits : We wait here until the entire byte is recieved, once recieved, we push it into a reading buffer(`m_readingBuffer`) which will be poped from upon `read()` call. Then we change state to ReceivingFinishBit.
* ReceivingFinishBit : If we recieve a ONE here, it means the frame is finished and we get back to Idle state to listen for new frames.
* SendingStartSignal : Sending a logical 0 on the medium indicates new incoming frame. We enter this state once the `write()` API is called. Then we change state to SendingDataBits.
* SendingDataBits : We pop from writing buffer and write it over the medium. Then we change state to SendingFinishSignal.
* SendingFinishSignal : Sending a ONE indicates end of a frame. At this point, we again check to see whether we have anything left in the buffer. If so, we get back to SendingStartSignal state to send the new frame.

## Sketch and Results
The design of sketch is pretty the same as before with the difference in scenario. On Esp8266 side, we generate a random memory address and send it to USB:
```cpp
std::random_device rd;
std::mt19937 gen(rd());
std::uniform_int_distribution<int> dist(0, 255);
Byte address = dist(gen);
node()->usart.write(address);
```
When USB receives the memory address, it sends the content of that memory block back to microcontroller:
```cpp
Byte address = node()->usart.read();
if(address != 0x00){
    node()->usart.write(m_storage[address]);
}
```
Below, we see a successful execution of this algorithm.

![usart_output](assets/USART_output.png)

From the above figure, we can see that on address *0xbf*, we have *0x82*:

![memory](assets/memory.png)

## Questions
### 1. Why are start and stop bits not confused with data bits?

USART communication uses a frame structure controlled by a finite state machine.

The communication line normally remains in the idle state at logic `1`.

When transmission begins:

- The sender drives the line to `0`
- This transition is interpreted as the **Start Bit**

After detecting the Start Bit, the receiver knows that a new frame has started and begins reading a fixed number of data bits.

In this project:

- 8 data bits are expected
- After reading 8 bits, the receiver expects a Stop Bit

Because the receiver already knows the expected frame structure, it does not reinterpret ordinary data bits as Start or Stop bits.

### 2. Without a clock line, how does USART detect data correctly?

USART is an asynchronous protocol, meaning it does not use a separate clock signal.

Instead, both devices agree beforehand on a shared baud rate.

The receiver continuously monitors the communication line while it remains idle at logic `1`.

When the line transitions from `1` to `0`, the receiver detects the Start Bit and activates its internal timing mechanism.

Using the agreed baud rate, the receiver samples the line at specific time intervals, typically near the middle of each bit duration.

This allows the receiver to correctly reconstruct incoming bits even without a dedicated clock line.

The Start Bit therefore acts as an initial synchronization signal between sender and receiver.


### 3. Can USART be implemented in software using ordinary GPIO pins?

Yes. USART can be implemented entirely in software using ordinary digital GPIO pins. This technique is commonly called:

- Software UART
- Bit-banging

In this approach, software manually:

- Changes output pin levels at precise times
- Samples input pin states at precise intervals

However, software USART is more difficult than software implementations of synchronous protocols such as I2C because USART lacks a shared clock line.

Challenges of Software USART include:

1. Precise Timing Requirements

    The software must detect the Start Bit accurately and sample incoming bits at exact intervals.
    Any timing delay may corrupt communication.

2. Higher CPU Usage

    The processor must continuously manage transmission timing in software, increasing CPU load.

3. Full-Duplex Complexity

    Supporting simultaneous transmission and reception is significantly harder in software because both operations require precise timing at the same time.


4. Baud Rate Limitations

    At high baud rates, software timing becomes increasingly unreliable.

    Hardware USART peripherals are therefore preferred for high-speed or stable communication.

# I2C Mux
This implementation demonstrates a communication system between a Esp8266, an I2C MUX, and two VL530Xs, using **USART** and **I2C** protocols. 


### I2C MUX Side

The MUX firmware is responsible for receiving a channel selection command from the microcontroller, activating the corresponding I2C bus, reading sensor data, and forwarding the result back over USART.

**Main States:**

- **ChoosingSensor**  
  The MUX listens on USART and waits for a non‑zero byte indicating which I2C channel (sensor) should be selected.

- **InitI2C**  
  After receiving a valid channel number, the MUX selects the corresponding I2C instance and initializes communication with the sensor address.

- **ReceivingData**  
  The MUX runs the I2C state machine, waits until sensor data becomes available, and then reads a byte from the I2C bus.

- **SendingData**  
  The received sensor data is sent back to the microcontroller using USART, and the system returns to the `ChoosingSensor` state.


### Microcontroller Side

The ESP8266 acts as the system controller and periodically requests data from different sensors through the I2C MUX.

**Main States:**

- **SendingAddress**  
  The microcontroller sends a channel number over USART to the MUX. The channel value alternates between sensors, simulating sequential access.

- **ReceivingData**  
  After sending the channel number, the microcontroller waits for the MUX to respond with sensor data. Once data is received, it is printed for debugging and logging purposes.

After receiving data, the state machine returns to `SendingAddress`, allowing continuous cyclic sensor polling.

## Questions

### 1. Explain the `reverse` function in `Byte.h`

The `reverse` function reverses the bit order inside a byte.

For example:

```text
00010010
```

becomes:

```text
01001000
```

This operation swaps the least-significant bit with the most-significant bit and continues for all remaining bits.

This function is useful when two systems expect different bit transmission orders.

For example:

- Some protocols transmit MSB first
- Others transmit LSB first

In real hardware systems, bit ordering issues do exist, but they are usually handled automatically by:

- Shift registers
- Communication peripherals
- Hardware drivers

rather than by manually reversing bits in software.

For example:

- I2C typically transmits MSB first
- UART/USART commonly transmits LSB first

Therefore, the `reverse` function is mainly useful for simulation, debugging, or protocol adaptation.



### 2. Explain the `takeNthBit` functions and their differences

The `takeNthBit` functions extract a specific bit from a numeric value.

The basic idea is:

```cpp
(value >> n) & 1
```

which shifts the desired bit into position and masks all other bits.

* Runtime Version

    ```cpp
    takeNthBit(value, n)
    ```

    In this version:

    - The bit index is determined during program execution
    - Useful when the requested bit position changes dynamically

    If the bit index is invalid, the function may return an error state.


* Compile-Time Version

    ```cpp
    takeNthBit<value, n>()
    ```

    In this template-based version:

    - The bit index is known at compile time
    - Validation occurs during compilation
    - Invalid bit positions produce compile-time errors

    This version is more efficient and safer for fixed bit operations.


* Difference Between Them

    | Runtime Version                  | Compile-Time Version               |
    | -------------------------------- | ---------------------------------- |
    | Bit index known during execution | Bit index known during compilation |
    | More flexible                    | More optimized                     |
    | Runtime validation               | Compile-time validation            |

    These functions are useful in low-level protocol implementations where bytes must be manipulated bit-by-bit.



### 3. Explain `attachPinToCommunicationClock` from the `Board` class

`attachPinToCommunicationClock` connects a board pin to the processor’s communication clock signal.

Its purpose is to automatically propagate clock transitions onto a GPIO pin used as a communication clock line.

Conceptually, the function connects the processor’s internal clock event:

```cpp
communicationClockChanged
```

to a physical communication pin such as SCL.

Whenever the processor clock changes state, the connected pin automatically updates as well.

This mechanism is especially important for synchronous protocols such as I2C, where all devices must observe the same clock signal.

In this project:

- The ESP8266 acts as the clock master
- The VL530X sensor reacts to SCL rising edges
- Communication timing is synchronized through the shared clock line

Without this mechanism, devices might be electrically connected but still fail to communicate correctly due to timing mismatches.

Unlike I2C, USART does not require this feature because USART communication is asynchronous and does not use a shared clock signal.

# Contribution of Members

* I2C initial design : Javad and Mahdi Nouri
* I2C debug and finalization : Mehdi Jamalkhah and Mobina
* USART initial design : Javad and Mobina
* USART debug finalization : Mehdi Jamalkhah and Mobina
* I2C mux(E2E) : Mehdi Jamalkhah
* Report : Javad and Mahdi Nouri
* Questions : Mobina and Mahdi Nouri



