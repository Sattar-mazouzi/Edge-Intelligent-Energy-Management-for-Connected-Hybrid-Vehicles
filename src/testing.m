% Open serial port
s = serialport("COM3", 115200);

% Value to send
val = single(5);

% Convert float → raw 4 bytes
txBytes = typecast(val, 'uint8');


% Wait until 4 bytes are echoed back
while s.NumBytesAvailable > 0
    rxBytes = read(s, 1, "uint16")
end

% Read echoed bytes


