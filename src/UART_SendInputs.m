function u = UART_SendInputs(s,input)


AccelPdl    = input(1);
DecelPdl    = input(2);
VehSpdFdbk  = input(3);
EngSpdFdbk  = input(4);
BattSoc     = input(5);
BattPwr     = input(6);
MotSpd      = input(7);
EngTrqOut   = input(8);
Cltch1State = input(9);
Cltch2State = input(10);
Chrg        = input(11);
BattV       = input(12);
TransGear   = input(13);

floats = single([AccelPdl, DecelPdl, VehSpdFdbk, EngSpdFdbk, ...
                 BattSoc, BattPwr, MotSpd, EngTrqOut, ...
                 Cltch1State, Cltch2State, Chrg, ...
                 BattV, TransGear]);

%floatBytes = typecast(floats, 'uint8');   % 10 floats → 40 bytes
%boolBytes  = uint8([Cltch1State, Cltch2State, Chrg]); % 3 booleans → 3 bytes
%startMarker = uint8(170); % 0xAA
%packet = [startMarker,floats, boolBytes];         % Final 43-byte packet

% Example: send over UART

write(s, floats, "single");

u = floats;

end
