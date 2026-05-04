function u = UART_SendInputs(s,input)


AccelPdl    = input(20161,1);
DecelPdl    = input(20161,2);
VehSpdFdbk  = input(20161,3);
EngSpdFdbk  = input(20161,4);
BattSoc     = input(20161,5);
BattPwr     = input(20161,6);
MotSpd      = input(20161,7);
EngTrqOut   = input(20161,8);
Cltch1State = input(20161,9);
Cltch2State = input(20161,10);
Chrg        = input(20161,11);
BattV       = input(20161,12);
TransGear   = input(20161,13);

floats = single([AccelPdl, DecelPdl, VehSpdFdbk, EngSpdFdbk, ...
                 BattSoc, BattPwr, MotSpd, EngTrqOut, ...
                 BattV, TransGear]);

floatBytes = typecast(floats, 'uint8');   % 10 floats → 40 bytes
boolBytes  = uint8([Cltch1State, Cltch2State, Chrg]); % 3 booleans → 3 bytes
startMarker = uint8(170); % 0xAA
packet = [startMarker,floatBytes, boolBytes];         % Final 43-byte packet

% Example: send over UART

write(s, packet, "uint8");

u = packet;

end
