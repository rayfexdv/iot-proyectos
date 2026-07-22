-- Tabla de telemetría de riego
CREATE TABLE irrigation_logs (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    soil_moisture_level INT NOT NULL,
    pump_duration_seconds INT NOT NULL,
    timestamp TIMESTAMP WITH TIME ZONE DEFAULT timezone('utc'::text, now())
);
