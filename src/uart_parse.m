% Configure serial port
port = "COM3";          % change to your ESP32 COM port
baud = 115200;
s = serialport(port, baud);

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
    if (s.NumBytesAvailable > 0 ) && (stat == 1)
        data = readline(s)  
        %%read(s,15,"char")
        % parse your structured packets here
       stat  = 0 ;
    end
   if stat == 0  
   write(s,"hello","char")
   stat = 1; 
   end 
end
