% --- CONFIGURACIÓN ---
baseUrl = "https://fluffy-funicular-4j9wxwrxw67vh755g-5003.app.github.dev/";
urlLecturas = baseUrl + "/lecturas";
urlPromedio = baseUrl + "/promedio";
urlMaximo   = baseUrl + "/maximo";
urlMinimo   = baseUrl + "/minimo";

% Configurar opciones para evitar timeout corto con Codespaces
opciones = weboptions('Timeout', 10, 'ContentType', 'json');

% --- PREPARAR GRÁFICA EN VIVO ---
figure('Name', 'Monitor IoT Báscula HX711 - Tiempo Real', 'Color', 'w');
hLinea = animatedline('Color', [0 0.4470 0.7410], 'LineWidth', 2, 'Marker', 'o', 'MarkerSize', 4);
grid on;
xlabel('Muestra (#ID en SQL)');
ylabel('Peso medido');
ylim([0 100]); % Ajusta según tu rango máximo esperado

% --- BUCLE EN TIEMPO REAL (Cierra la ventana de la gráfica para detener) ---
while ishandle(hLinea)
    try
        % 1. Consultar datos e indicadores desde tu API en Codespaces
        lecturas = webread(urlLecturas, opciones);
        prom     = webread(urlPromedio, opciones);
        maxi     = webread(urlMaximo, opciones);
        mini     = webread(urlMinimo, opciones);

        if ~isempty(lecturas)
            % Ordenar cronológicamente (tu API devuelve DESC)
            lecturas = flipud(lecturas);
            
            ids   = [lecturas.id];
            pesos = [lecturas.peso];

            % Actualizar puntos de la gráfica
            clearpoints(hLinea);
            addpoints(hLinea, ids, pesos);

            % Mostrar los 3 indicadores en el título de la gráfica
            titulo = sprintf('Tiempo Real | Promedio: %.2f | Máx: %.2f | Mín: %.2f', ...
                             prom.promedio_peso, maxi.peso_maximo, mini.peso_minimo);
            title(titulo, 'FontSize', 11);
            
            drawnow;
        end
    catch ME
        disp("Esperando conexión con Codespaces: " + ME.message);
    end
    
    pause(2); % Consulta cada 2 segundos (al ritmo del ESP32)
end