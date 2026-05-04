function [EngTrqCmd, MotTrqCmd, BrkCmd, Cltch1Cmd, StartCmd] = UART_ReceiveOutputs()

%#codegen


% Expected packet length (5 outputs)
rxLen = 5;

% Default outputs
EngTrqCmd = 0; MotTrqCmd = 0; BrkCmd = 0; Cltch1Cmd = 0; StartCmd = 0;

% Read if enough bytes available
if s.NumBytesAvailable >= rxLen
    rxData = read(s, rxLen, "uint8");
    EngTrqCmd  = rxData(1);
    MotTrqCmd  = rxData(2);
    BrkCmd     = rxData(3);
    Cltch1Cmd  = rxData(4);
    StartCmd   = rxData(5);
end

end
