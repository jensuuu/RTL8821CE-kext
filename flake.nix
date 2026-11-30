{
  description = "Cross-build RTL8821CEwifi.kext (macOS 15.x) from Linux/Nix using your own Apple SDK";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";

  outputs = { self, nixpkgs }:
    let
      systems = [ "x86_64-linux" "aarch64-linux" ];
      # requireFile derivations count as unfree; allow only the Apple SDK tarball, nothing else.
      pkgsFor = system: import nixpkgs {
        inherit system;
        config.allowUnfreePredicate = pkg:
          builtins.elem (nixpkgs.lib.getName pkg) [ "MacOSX15.5.sdk.tar.xz" ];
      };
      forAll = f: nixpkgs.lib.genAttrs systems (s: f (pkgsFor s));
    in {
      packages = forAll (pkgs: rec {
        # Apple SDK: NOT downloaded. You must add it to the store yourself, see README.
        macosx-sdk = pkgs.callPackage ./nix/sdk.nix { };

        kext = pkgs.callPackage ./nix/kext.nix { inherit macosx-sdk; src = ./src; };

        # Same build, but keeps going past compile errors and still produces
        # a report. Useful while the source tree is incomplete.
        kext-diagnostic = kext.override { allowIncomplete = true; };

        default = kext;
      });

      devShells = forAll (pkgs: {
        default = pkgs.mkShell {
          packages = with pkgs; [ llvmPackages.clang-unwrapped llvmPackages.lld llvmPackages.llvm python3 rcodesign ];
        };
      });
    };
}
