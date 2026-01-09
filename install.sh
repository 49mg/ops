#!/bin/bash

REPO_URL="https://github.com/49mg/ops.git"
BINARY_NAME="ops"
INSTALL_DIR="/usr/local/bin"
TEMP_DIR="ops_build_tmp"

echo "📥 Oh Please, Saving you... Downloading OPS..."

mkdir -p /tmp/$TEMP_DIR
cd /tmp/$TEMP_DIR || exit

if git clone "$REPO_URL" .; then
    echo "✅ Repository cloned successfully."
else
    echo "❌ Failed to clone repository."
    exit 1
fi

echo "🛠️  Compiling $BINARY_NAME..."
if make; then
    echo "✅ Compiled successfully."
else
    echo "❌ Compilation failed."
    exit 1
fi

echo "🚀 Installing to $INSTALL_DIR (sudo required)..."
sudo mv "$BINARY_NAME" "$INSTALL_DIR/"
sudo chmod +x "$INSTALL_DIR/$BINARY_NAME"

cd /tmp
rm -rf "$TEMP_DIR"

echo "-----------------------------------------------"
echo "🎉 Installation Complete!"
echo "Run: $BINARY_NAME <service_name> -s"
echo "-----------------------------------------------"
