% Configure serial port
delete(s)
s = serialport("COM3", 115200);

u = out.simout; 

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
    if (s.NumBytesAvailable >=44 ) && (stat == 1)
        %data = readline(s)  
       raw = read(s, 44, "uint8")   % parse your structured packets here
       if raw(1) == 170            % check marker
            data = raw(2:end);      % actual 43-byte packet
            disp(data);
        end
       stat  = 0 ;
    end
   if stat == 0  
   UART_SendInputs(s,u);
   stat = 1; 
   end 
end
