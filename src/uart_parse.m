%% PIL Verification Script: Replay Simulink HCM inputs on ESP32-C3 over UART
% Expects 'out' (SimulationOutput) in the MATLAB base workspace with:
%   out.simout  : N x 13 double (HCM inputs)
%   out.simout1 : N x 6  double (HCM reference outputs)
%
% Outputs saved to workspace:
%   esp32_out   : N x 6 double (ESP32-C3 PIL outputs)
%   sim_out     : N x 6 double (Simulink reference outputs)
%   pil_err     : N x 6 double (esp32_out - sim_out)
%   pil_metrics : table of MaxAbsErr, RMSE, MAE per output channel

%% ===================== User Configuration =====================
COM_PORT   = "COM5";
BAUD_RATE  = 921600;   % Must match UART_BAUD_RATE in main.c (use 460800/115200 if cable drops bytes)
BATCH_SIZE = 16;       % 16 = fast batched replay (~10x faster); set to 1 for strict 1-by-1 lock-step
MAX_SAMPLES = inf;     % Set e.g. 10000 for a quick test, or inf to run all samples in out.simout
%% ==============================================================

%% 1. Validate workspace data
if ~exist('out', 'var')
    error("Variable 'out' not found in workspace. Run the Simulink model or load your saved SimulationOutput first.");
end

u_all = double(out.simout);
y_ref = double(out.simout1);

if size(u_all, 2) ~= 13
    error("Expected out.simout to have 13 columns, got %d.", size(u_all, 2));
end
if size(y_ref, 2) ~= 6
    error("Expected out.simout1 to have 6 columns, got %d.", size(y_ref, 2));
end

N = min([size(u_all, 1), size(y_ref, 1), MAX_SAMPLES]);
u_single = single(u_all(1:N, :));
sim_out  = y_ref(1:N, :);

%% 2. Protocol constants (must match main.c)
HDR0      = uint8(hex2dec('AA'));
HDR1      = uint8(hex2dec('55'));
END_MARK  = uint8(hex2dec('FF'));
CMD_STEP  = uint8(hex2dec('01'));
CMD_RESET = uint8(hex2dec('02'));

TX_FRAME_BYTES = 56;  % [0xAA, 0x55, 0x01, 13*4 bytes, 0xFF]
RX_FRAME_BYTES = 28;  % [0xAA, 0x55, 0x01,  6*4 bytes, 0xFF]
RESET_FRAME    = [HDR0, HDR1, CMD_RESET, END_MARK];

%% 3. Open serial port & handshake (RESET ESP32 controller state)
if exist('s', 'var')
    clear s;
end
s = serialport(COM_PORT, BAUD_RATE, "Timeout", 5);
cleanupPort = onCleanup(@() delete(s));

fprintf("Connecting to ESP32-C3 on %s @ %d baud...\n", COM_PORT, BAUD_RATE);
pause(0.5);  % Allow ESP32-C3 to finish booting if opening COM toggled reset
flush(s);

connected = false;
for attempt = 1:15
    flush(s);
    write(s, RESET_FRAME, "uint8");
    pause(0.25);
    if s.NumBytesAvailable >= 4
        raw = read(s, s.NumBytesAvailable, "uint8");
        % Look for [0xAA, 0x55, 0x02, 0xFF] anywhere in response (ignores boot noise)
        idxAck = strfind(double(raw), double(RESET_FRAME));
        if ~isempty(idxAck)
            connected = true;
            break;
        end
    end
end

if ~connected
    error("Failed to receive RESET ACK from ESP32-C3 on %s. Check COM port, baud rate (%d), and firmware.", COM_PORT, BAUD_RATE);
end
flush(s);
fprintf("ESP32-C3 ready and controller state reset. Running PIL replay for %d samples (batch=%d)...\n", N, BATCH_SIZE);

%% 4. Stream inputs to ESP32-C3 and collect outputs
esp32_out = zeros(N, 6, 'double');
tStart = tic;
tLastPrint = tStart;

for iStart = 1:BATCH_SIZE:N
    iEnd = min(iStart + BATCH_SIZE - 1, N);
    B = iEnd - iStart + 1;

    % Pack B input frames into a contiguous 56*B uint8 vector
    payloadBytes = reshape(typecast(reshape(u_single(iStart:iEnd, :).', 1, []), 'uint8'), 52, B);
    txFrames = [ ...
        repmat([HDR0; HDR1; CMD_STEP], 1, B); ...
        payloadBytes; ...
        repmat(END_MARK, 1, B) ...
    ];
    write(s, txFrames(:).', "uint8");

    % Read B output frames (28*B bytes)
    rxRaw = read(s, RX_FRAME_BYTES * B, "uint8");
    if numel(rxRaw) ~= RX_FRAME_BYTES * B
        error("UART timeout at sample %d (expected %d bytes, received %d).", iStart, RX_FRAME_BYTES * B, numel(rxRaw));
    end

    rxFrames = reshape(rxRaw, RX_FRAME_BYTES, B);

    % Verify framing markers for every frame in the batch
    validHdr = all(rxFrames(1, :) == HDR0) && all(rxFrames(2, :) == HDR1) && all(rxFrames(3, :) == CMD_STEP);
    validEnd = all(rxFrames(RX_FRAME_BYTES, :) == END_MARK);
    if ~(validHdr && validEnd)
        error("Framing error detected in batch starting at sample %d. Try lowering BAUD_RATE or BATCH_SIZE.", iStart);
    end

    % Unpack 6 float32 outputs per frame
    outPayload = rxFrames(4:27, :);
    yBatch = reshape(typecast(uint8(outPayload(:)), 'single'), 6, B).';
    esp32_out(iStart:iEnd, :) = double(yBatch);

    % Progress update every 2 seconds
    if toc(tLastPrint) >= 2.0 || iEnd == N
        elapsed = toc(tStart);
        rate = iEnd / elapsed;
        eta = (N - iEnd) / max(rate, 1);
        fprintf("  Progress: %6d / %d (%5.1f%%) | %.0f samples/s | ETA: %.1f s\n", ...
            iEnd, N, 100 * iEnd / N, rate, eta);
        tLastPrint = tic;
    end
end

totalTime = toc(tStart);
fprintf("PIL replay completed in %.2f s (%.0f samples/s).\n\n", totalTime, N / totalTime);

% Release serial port
clear cleanupPort s;

%% 5. Compute accuracy metrics
outputNames = ["EngTrqCmd", "MotTrqCmd", "BrkCmd", "Cltch1Cmd", "StartCmd", "Neutral"];
pil_err = esp32_out - sim_out;

maxAbsErr = max(abs(pil_err), [], 1).';
rmse      = sqrt(mean(pil_err.^2, 1)).';
mae       = mean(abs(pil_err), 1).';

pil_metrics = table(outputNames.', maxAbsErr, rmse, mae, ...
    'VariableNames', {'Signal', 'MaxAbsError', 'RMSE', 'MAE'});
disp("=== PIL Accuracy Summary (ESP32-C3 vs Simulink) ===");
disp(pil_metrics);

%% 6. Plot Comparison (ESP32-C3 vs Simulink) and Errors
sampleIdx = (1:N).';

figure('Name', 'PIL Comparison: ESP32-C3 vs Simulink', 'NumberTitle', 'off', 'Color', 'w');
tiledlayout(3, 2, 'TileSpacing', 'compact', 'Padding', 'compact');
for k = 1:6
    nexttile;
    plot(sampleIdx, sim_out(:, k), 'b-', 'LineWidth', 1.4, 'DisplayName', 'Simulink');
    hold on;
    plot(sampleIdx, esp32_out(:, k), 'r--', 'LineWidth', 1.0, 'DisplayName', 'ESP32-C3 PIL');
    hold off;
    grid on;
    title(outputNames(k), 'Interpreter', 'none');
    xlabel('Sample');
    if k == 1
        legend('Location', 'best');
    end
end
sgtitle(sprintf('HevP2PowertrainController PIL vs Simulink (%d samples)', N));

figure('Name', 'PIL Error: ESP32-C3 minus Simulink', 'NumberTitle', 'off', 'Color', 'w');
tiledlayout(3, 2, 'TileSpacing', 'compact', 'Padding', 'compact');
for k = 1:6
    nexttile;
    plot(sampleIdx, pil_err(:, k), 'k-', 'LineWidth', 1.0);
    grid on;
    title(sprintf('%s Error (Max=%.3g, RMSE=%.3g)', outputNames(k), maxAbsErr(k), rmse(k)), ...
        'Interpreter', 'none');
    xlabel('Sample');
    ylabel('ESP32 - Sim');
end
sgtitle('PIL Numerical Error (ESP32-C3 - Simulink)');
