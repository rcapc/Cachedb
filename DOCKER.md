# CacheDB Docker Documentation

This guide explains how to build and run CacheDB using Docker.

## Prerequisites

- **Docker**: [Install Docker Desktop](https://www.docker.com/products/docker-desktop)
- **Docker Compose**: Usually included with Docker Desktop

## Quick Start

### Using PowerShell (Windows)
```powershell
.\build-docker.ps1
```

### Using Bash (Linux/macOS)
```bash
chmod +x build-docker.sh
./build-docker.sh
```

### Manual Build and Run
```bash
docker-compose build --no-cache
docker-compose up -d
```

## Access the Services

- **Web Interface**: [http://localhost:5000](http://localhost:5000)
  - Default password: Check `config.json`
  
- **CacheDB Server**: `localhost:6379`
  - Use with any Redis-compatible client

## Docker Images

### `Dockerfile` - CacheDB Server
- **Base Image**: `ubuntu:22.04`
- **Language**: C++ 17
- **Port**: 6379
- **Entry Point**: `mydb_enhanced_server`

The server image includes:
- CMake build system
- GCC compiler
- libcurl for HTTP requests
- OpenSSL for encryption
- Multi-project and multi-database support
- Pub/Sub messaging
- Advanced caching policies (LRU/LFU/ARC)

### `Dockerfile.web` - Flask Web Interface
- **Base Image**: `python:3.11-slim`
- **Language**: Python 3.11
- **Port**: 5000
- **Entry Point**: Flask development/production server

The web interface includes:
- Flask web framework
- Database connection handling
- Project and database management UI
- Key-value pair browser

## Docker Compose Services

### Production Configuration (`docker-compose.yml`)
- **cachedb-server**: CacheDB database server
- **cachedb-web**: Flask web interface
- Health checks enabled
- Auto-restart on failure
- Persistent volume for data

### Development Configuration (`docker-compose.dev.yml`)
- Flask debug mode enabled
- Live code reload capability
- Development logging
- Same network connectivity as production

## Common Commands

### Start Services
```bash
docker-compose up -d
```

### Stop Services
```bash
docker-compose down
```

### View Logs
```bash
# All services
docker-compose logs -f

# Specific service
docker-compose logs -f cachedb-server
docker-compose logs -f cachedb-web
```

### Rebuild Images
```bash
docker-compose build --no-cache
```

### Run in Development Mode
```bash
docker-compose -f docker-compose.dev.yml up -d
```

### Access Container Shell
```bash
# Server
docker exec -it cachedb-server /bin/bash

# Web
docker exec -it cachedb-web /bin/bash
```

## Network Architecture

```
┌─────────────────────────────────────┐
│   Docker Compose Network            │
│   (cachedb-network - bridge)        │
│                                     │
│  ┌──────────────┐  ┌────────────┐ │
│  │ cachedb-web  │  │   Client   │ │
│  │ :5000        │→ │ :5000      │ │
│  └──────┬───────┘  └────────────┘ │
│         │                          │
│         ↓ (port 6379)             │
│  ┌──────────────┐                  │
│  │cachedb-server│→ Persistent      │
│  │  :6379       │  Volume (data)   │
│  └──────────────┘                  │
│                                    │
└─────────────────────────────────────┘
```

## Configuration

### Server Configuration (`config.json`)
```json
{
    "port": 6379,
    "password": "your_strong_server_password",
    "data_directory": "data",
    "cert_path": "",
    "key_path": ""
}
```

### Environment Variables

**Server**:
- `SERVER_PORT`: Port number (default: 6379)
- `DATA_DIR`: Data directory path (default: /app/data)

**Web Interface**:
- `FLASK_APP`: Flask application file (default: app.py)
- `FLASK_ENV`: Environment mode (production/development)
- `SERVER_HOST`: CacheDB server hostname (default: cachedb-server)
- `SERVER_PORT`: CacheDB server port (default: 6379)

## Volumes

- **cachedb-data**: Persistent storage for database files
  - Location: `/app/data`
  - Mounted to: `cachedb-server:/app/data`

## Health Checks

Both services include health checks:

- **Server**: TCP connection check on port 6379
- **Web**: HTTP GET request to root endpoint

Health checks run every 30 seconds with 3 retries and 3-second timeout.

## Troubleshooting

### Port Already in Use
```bash
# Find process using port 5000
lsof -i :5000

# Find process using port 6379
lsof -i :6379

# Kill process
kill -9 <PID>
```

### Docker Build Fails
```bash
# Clean build
docker system prune -a
docker-compose build --no-cache --progress=plain

# Check Docker resources
docker system df
```

### Cannot Connect to Server
```bash
# Check if services are running
docker-compose ps

# Check service logs
docker-compose logs cachedb-server

# Verify network connectivity
docker-compose exec cachedb-web ping cachedb-server
```

## Performance Optimization

### Production Settings
- Use `docker-compose.yml` (production config)
- Disable debug mode
- Use multi-stage builds for smaller images
- Enable health checks and auto-restart

### Development Settings
- Use `docker-compose.dev.yml` for debugging
- Enable Flask debug mode
- Use mounted volumes for live code reload
- Check logs frequently during development

## Building Custom Images

### Custom Server Image
```bash
docker build -f Dockerfile -t mydb-server:latest .
```

### Custom Web Interface
```bash
docker build -f Dockerfile.web -t mydb-web:latest .
```

## Support

For issues or questions:
1. Check logs: `docker-compose logs -f`
2. Review configuration files
3. Verify Docker and Docker Compose versions
4. Check system resources (CPU, memory, disk)
