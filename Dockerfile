# Multi-stage build for CacheDB Server (Linux)
FROM ubuntu:22.04 AS builder

# Install build dependencies
RUN apt-get update && apt-get install -y \
    cmake \
    build-essential \
    libcurl4-openssl-dev \
    libssl-dev \
    pkg-config \
    git \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /build

# Copy project files
COPY . .

# Build the server
RUN mkdir -p build && \
    cd build && \
    cmake -DCMAKE_BUILD_TYPE=Release .. && \
    cmake --build . --config Release

# Runtime stage
FROM ubuntu:22.04

WORKDIR /app

# Install runtime dependencies
RUN apt-get update && apt-get install -y \
    libcurl4 \
    libssl3 \
    && rm -rf /var/lib/apt/lists/*

# Copy built executables from builder
COPY --from=builder /build/build/mydb_enhanced_server /app/mydb_enhanced_server
COPY --from=builder /build/build/mydb_server /app/mydb_server

# Make executables executable
RUN chmod +x /app/mydb_enhanced_server /app/mydb_server

# Create data directory
RUN mkdir -p /app/data

# Copy config files
COPY config.json /app/config.json
COPY db.json /app/db.json 2>/dev/null || true

# Set environment variables
ENV SERVER_PORT=6379 \
    DATA_DIR=/app/data

# Expose port
EXPOSE 6379

# Health check
HEALTHCHECK --interval=30s --timeout=3s --start-period=5s --retries=3 \
    CMD nc -z localhost 6379 || exit 1

# Run the enhanced server
ENTRYPOINT ["/app/mydb_enhanced_server"]
