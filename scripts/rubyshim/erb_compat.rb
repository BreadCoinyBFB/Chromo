# Accept the legacy positional ERB.new(str, safe_level, trim_mode, eoutvar) form that
# OpenHarmony's isa/gen.rb uses; Ruby >= 3.2 only accepts keyword arguments.
require "erb"
class ERB
  alias_method :__chromo_orig_initialize, :initialize
  def initialize(str, *legacy, trim_mode: nil, eoutvar: "_erbout")
    trim_mode = legacy[1] if trim_mode.nil? && legacy.size >= 2
    eoutvar = legacy[2] if legacy.size >= 3
    __chromo_orig_initialize(str, trim_mode: trim_mode, eoutvar: eoutvar)
  end
end
