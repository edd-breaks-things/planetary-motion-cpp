{
  description = "Planetary Motion";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
    flake-utils.url = "github:numtide/flake-utils";
  };

  outputs = { self, nixpkgs, flake-utils }:
    flake-utils.lib.eachDefaultSystem (system:
      let
        pkgs = nixpkgs.legacyPackages.${system};
        
        # Define build and run scripts
        buildScript = pkgs.writeShellScriptBin "build" ''
          echo "🔨 Building project..."
          cmake -S . -B build -G Ninja
          cmake --build build
          echo "✅ Build complete!"
        '';
        
        runScript = pkgs.writeShellScriptBin "run" ''
          if [ ! -f build/bin/app ]; then
            echo "⚠️  Application not built yet. Building first..."
            ${buildScript}/bin/build
          fi
          echo "🚀 Running application..."
          ./build/bin/app
        '';
        
        cleanScript = pkgs.writeShellScriptBin "clean" ''
          echo "🧹 Cleaning build artifacts..."
          rm -rf build
          echo "✅ Clean complete!"
        '';
        
        rebuildScript = pkgs.writeShellScriptBin "rebuild" ''
          ${cleanScript}/bin/clean
          ${buildScript}/bin/build
        '';
        
        testScript = pkgs.writeShellScriptBin "test" ''
          echo "🧪 Running tests..."
          if [ -f build/bin/tests ]; then
            ./build/bin/tests
          else
            echo "No tests found. Build the project first."
          fi
        '';
      in
      {
        # Package definition (optional - for nix build)
        packages.default = pkgs.stdenv.mkDerivation {
          pname = "planetary-motion";
          version = "1.0.0";
          src = ./.;
          
          nativeBuildInputs = with pkgs; [
            cmake
            ninja
            pkg-config
          ];
          
          buildInputs = with pkgs; [
            SDL2
            SDL2_image
            SDL2_ttf
            SDL2_gfx
          ];
          
          configurePhase = ''
            cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
          '';
          
          buildPhase = ''
            cmake --build build
          '';
          
          installPhase = ''
            mkdir -p $out/bin
            cp build/bin/app $out/bin/planetary-motion
          '';
        };
        
        # App definitions
        apps = {
          # Default app (nix run)
          default = {
            type = "app";
            program = "${self.packages.${system}.default}/bin/planetary-motion";
          };
          
          # Test runner (nix run .#test)
          test = {
            type = "app";
            program = "${pkgs.writeShellScript "test-runner" ''
              echo "🧪 Running tests..."
              nix develop --command bash -c "
                if [ ! -d build ]; then
                  echo '📦 Building project first...'
                  cmake -S . -B build -G Ninja
                fi
                cmake --build build
                if [ -f build/bin/tests ]; then
                  echo '✅ Running test suite...'
                  ./build/bin/tests
                else
                  echo '⚠️  No test executable found.'
                fi
              "
            ''}";
          };
          
          # Development build (nix run .#dev-build)
          dev-build = {
            type = "app";
            program = "${pkgs.writeShellScript "dev-build" ''
              echo "🔨 Building in development mode..."
              nix develop --command bash -c "
                cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
                cmake --build build
                echo '✅ Development build complete!'
              "
            ''}";
          };
          
          # Clean build (nix run .#clean)
          clean = {
            type = "app";
            program = "${pkgs.writeShellScript "clean" ''
              echo "🧹 Cleaning build artifacts..."
              rm -rf build result
              echo "✅ Clean complete!"
            ''}";
          };
        };
        
        devShells.default = pkgs.mkShell {
          buildInputs = with pkgs; [
            # C++ compiler with C++23 support
            clang
            llvmPackages.libcxxClang
            
            # Build tools
            cmake
            ninja
            pkg-config
            
            # Debugging and analysis tools
            gdb
            clang-tools # includes clang-format, clang-tidy
            
            # Documentation
            doxygen
            graphviz
            
            # Testing
            gtest
            
            # Graphics libraries
            SDL2
            SDL2_image
            SDL2_ttf
            SDL2_gfx
            
            # Development scripts
            buildScript
            runScript
            cleanScript
            rebuildScript
            testScript
          ];

          shellHook = ''
            echo "🚀 C++23 Development Environment"
            echo "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━"
            echo "Compiler: $(clang++ --version | head -n1)"
            echo "CMake: $(cmake --version | head -n1)"
            echo ""
            echo "📦 Available commands:"
            echo "  build    - Build the project"
            echo "  run      - Run the application"
            echo "  clean    - Clean build artifacts"
            echo "  rebuild  - Clean and rebuild"
            echo "  test     - Run tests"
            echo ""
            echo "💡 You can also use:"
            echo "  nix build  - Build a release version"
            echo "  nix run    - Build and run directly"
          '';

          # Environment variables
          CXXFLAGS = "-std=c++23";
        };
      });
}