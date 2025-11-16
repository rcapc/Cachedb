#!/bin/bash
# Build and run CacheDB with Docker Compose

set -e

echo "🐳 CacheDB Docker Build Script"
echo "=============================="
echo ""

# Colors
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Check if Docker is installed
if ! command -v docker &> /dev/null; then
    echo -e "${RED}❌ Docker is not installed. Please install Docker first.${NC}"
    exit 1
fi

# Check if Docker Compose is installed
if ! command -v docker-compose &> /dev/null; then
    echo -e "${RED}❌ Docker Compose is not installed. Please install Docker Compose first.${NC}"
    exit 1
fi

echo -e "${YELLOW}📦 Building Docker images...${NC}"

# Build images
docker-compose build --no-cache

echo -e "${GREEN}✅ Build completed successfully!${NC}"
echo ""
echo -e "${YELLOW}🚀 Starting CacheDB services...${NC}"
echo ""

# Start services
docker-compose up -d

echo ""
echo -e "${GREEN}✅ CacheDB is running!${NC}"
echo ""
echo "Services:"
echo "  📊 Web Interface: http://localhost:5000"
echo "  💾 CacheDB Server: localhost:6379"
echo ""
echo "Commands:"
echo "  View logs:     docker-compose logs -f"
echo "  Stop services: docker-compose down"
echo "  Server logs:   docker-compose logs cachedb-server"
echo "  Web logs:      docker-compose logs cachedb-web"
echo ""
