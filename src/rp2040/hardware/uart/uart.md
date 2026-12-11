@defgroup rp2040_uart The UART module of the RP2040.

The RP2040 has two UART controllers, UART0 and UART1. Configure the GPIO pin mux for the selected UART's TX and RX pins
separately before using this driver. The configured peripheral clock must match the clock supplied to the UART baud-rate
generator (normally `clk_peri`).

`configure` accepts a baud rate, peripheral-clock frequency, word length, parity, stop-bit count, and FIFO selection. It
rejects invalid values and baud rates the divisor cannot represent without changing the existing configuration. The
configuration method waits for any existing transmission to finish before changing settings. The blocking read and write
methods transfer the entire supplied span, and the string-view `write_blocking` overload sends exactly its characters,
including embedded null characters and without appending a terminator. These methods can wait indefinitely if the receive
FIFO remains empty, the transmit FIFO remains full, or a transmission does not complete.

The driver reports `ERROR_STATE` from `read_blocking` if any received character has a framing, parity, break, or overrun
error. The associated data bytes are still copied into the supplied buffer.

@ingroup rp2040_hardware