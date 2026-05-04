% Setup serial port
try
    s= serialport("COM3", 115200);
catch EM
    disp('Error opening serial port: ' + string(EM.message));
end