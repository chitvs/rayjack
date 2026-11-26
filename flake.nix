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
      devShells.${system}.default = pkgs.mkShell {
        packages = [
          pkgs.raylib
          pkgs.pkg-config
          pkgs.gnumake
        ];
      };
    };
}
