{
  description = "A minimal blackjack implementation with raylib";

  # packages come from the stable NixOS 26.05 branch
  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-26.05";

  outputs = { self, nixpkgs }:
    let
      # build for the usual Linux architecture
      system = "x86_64-linux";
      pkgs = nixpkgs.legacyPackages.${system};
    in
    {
      packages.${system}.default = pkgs.stdenv.mkDerivation {
        pname = "rayjack";
        version = "0.2.0";
        src = ./.;

        __structuredAttrs = true;
        strictDeps = true;
        doCheck = true;

        nativeBuildInputs = [ pkgs.pkg-config ];
        buildInputs = [ pkgs.raylib ];

        makeFlags = [ "PREFIX=${placeholder "out"}" ];

        meta.mainProgram = "rayjack";
      };

      devShells.${system}.default = pkgs.mkShell {
        packages = [
          pkgs.raylib
          pkgs.pkg-config
          pkgs.gnumake
        ];
      };
    };
}
