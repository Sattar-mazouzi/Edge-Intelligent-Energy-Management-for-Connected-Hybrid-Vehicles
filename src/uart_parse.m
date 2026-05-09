% Configure serial port
delete(s)
s = serialport("COM3", 115200);

% Value to send
val = single(1.654);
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
START_MARKER = uint8(hex2dec('AA'));
START_MARKER = uint8(hex2dec('FF'));
% Now process actual application data
stat = 0; 
while true
   if(stat==1)
   if s.NumBytesAvailable >= 0
        %raw = readline(s)  
        marker_byet = read(s, 1, "uint8");
        if marker_byet == 0xAA

        rxBytes = read(s, 6, "single");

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
   write(s, 5850.27852, "single");
   stat = 1; 
   end 
end
