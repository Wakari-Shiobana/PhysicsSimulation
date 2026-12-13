This is the physical simulation of collision model and SPH fluid model.
You can put 

    xmake run collision

to start collision model simulation or 

    xmake run fluid

to start fluid simulation.
There are several hyperparameters saved in include/Core/Config.h, include/Collision/CollisionConfig.h and include/Fluid/FluidConfig.h, you can change them as you like.

If you want to play background music, you can add your mp3 file to assets/music/ and change its name to "collision.mp3" or "fluid.mp3".

## License

The code of this project is released under the MIT License, see [LICENSE](LICENSE).
Third-party components and their licenses are listed in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
