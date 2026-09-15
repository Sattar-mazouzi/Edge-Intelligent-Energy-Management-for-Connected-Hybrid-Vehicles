% Configure serial port
%delete(s)
s = serialport("COM6", 115200);
%u = out.simout;
AccelPdl    = 50.685;
DecelPdl    = 8453.98465;
VehSpdFdbk  = 8451.451;
EngSpdFdbk  = 0.655445;
BattSoc     = 1.00654;
BattPwr     = 54.332065;
MotSpd      = 0.00032648;
EngTrqOut   = -3154.5;
Cltch1State = 1;
Cltch2State = 0;
Chrg        = 532.52;
BattV       = 9.6532654;
TransGear   = 5;

% Start and End packet Markers
START_MARKER = uint8(hex2dec('AA'));
END_MARKER = uint8(hex2dec('FF'));

packet = single([AccelPdl, DecelPdl,VehSpdFdbk, EngSpdFdbk, BattSoc, ... 
    BattPwr, MotSpd, EngTrqOut, Cltch1State, Cltch2State, Chrg, BattV, TransGear]);
% Value to send
% Buffer to accumulate incoming text
buffer = "";

disp("Waiting for ESP32 to signal APP_READY...");

while true
    % Read available bytes
    if s.NumBytesAvailable > 0
        data = readline(s);   % read one line at a time
        buffer = string(data);

        % Check for marker
       if contains(buffer, "APP_READY")
            disp("Marker detected. Starting data processing...");
            break;
        end

    end
   
end

% Now process actual application data
stat = 0; 
while true
   if(stat==1)
   if s.NumBytesAvailable >= 0
        %raw = readline(s)  
        marker_byet = read(s, 1, "uint8");
        if marker_byet == 0xAA

        rxBytes = read(s, 13, "single");

        endByte = read(s, 1, "uint8");

        if endByte == 0xFF
            
            disp("Received value: " + rxBytes);
        end
        end
        % Convert back to float
        %rxVal = typecast(uint8(rxBytes), 'uint16')
   end
        stat  = 0 ;
   end
   if stat == 0  
   write(s, START_MARKER, "uint8");    
   write(s, packet, "single");
   write(s, END_MARKER, "uint8");
   stat = 1; 
   end 
end
