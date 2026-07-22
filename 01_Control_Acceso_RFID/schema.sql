-- Tabla de credenciales permitidas
CREATE TABLE allowed_tags (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    rfid_uid VARCHAR(50) UNIQUE NOT NULL,
    owner_name VARCHAR(100),
    is_active BOOLEAN DEFAULT true,
    created_at TIMESTAMP WITH TIME ZONE DEFAULT timezone('utc'::text, now())
);

-- Tabla de historial de accesos
CREATE TABLE access_logs (
    id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
    rfid_uid VARCHAR(50) NOT NULL,
    access_granted BOOLEAN NOT NULL,
    timestamp TIMESTAMP WITH TIME ZONE DEFAULT timezone('utc'::text, now())
);

-- Políticas de seguridad básica (RLS) se pueden añadir luego.
