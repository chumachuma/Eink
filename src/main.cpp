#include "EInk.hpp"
#include "CLI11.hpp"
#include "StdinPipe.hpp"

int main(int argc, char* argv[])
{
  int error;

  CLI::App app
  {
     "eink interacts with the waveshare display to display custom text or images.\n"
     "It keeps a persistent memory between sessions stored in /tmp/eink_log.\n"
     "Since the display requires time to be refreshed only one instance of eink can be run.\n"
     "  This is accomplished using a file as semaphore.\n"
     "The default logging option implements word wrapping.\n"
     "An optional configuration file can be passed to specify magins and vertical and horizontal spacing.\n"
  };

  ViewData data;

  app.add_option("-m,--message", data.message, "Log text to the display");
  app.add_option("-p,--picture", data.bmpPath, "Draw image to the display. "
                 "The image must be a 360x240 black and white bitmap")
    ->option_text("BMP_PATH");
  app.add_option("-f,--font", data.fontSize, "Set font size: 8, 12, 16, 20, 24")
    ->option_text("SIZE");
  app.add_option("-r,--rotate", data.angle, "Rotates the input 0, 90, 180 or 270 degrees")
    ->option_text("ANGLE");
  app.add_flag("-i,--invert", data.invert, "Invert black and white color");
  app.add_flag("-c,--clear", data.clear, "Clears the display");

  try
  {
    app.parse(argc, argv);
  }
  catch ( const CLI::ParseError& error)
  {
    return app.exit(error);
  }

  auto pipeInput = CLI::StdinPipe();
  data.message.insert(data.message.begin(), pipeInput.begin(), pipeInput.end());

  EInk eink{};
  eink.SetViewData(data);
  error = eink.Run();

  return error;
}
