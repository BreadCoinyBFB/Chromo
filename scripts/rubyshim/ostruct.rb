# Minimal OpenStruct for Ruby >= 3.5/4.0 where ostruct is no longer in the default stdlib.
# Only used to run OpenHarmony's isa/gen.rb template generators; behaviour follows stdlib OpenStruct
# for the subset those scripts use (dynamic attrs, [], []=, to_h, each_pair, dig, respond_to?, ==).
class OpenStruct
  def initialize(hash = nil)
    @table = {}
    hash&.each_pair { |k, v| @table[k.to_sym] = v }
  end
  def [](name) = @table[name.to_sym]
  def []=(name, value)
    @table[name.to_sym] = value
  end
  def to_h(&blk) = blk ? @table.to_h(&blk) : @table.dup
  def each_pair(&blk)
    return to_enum(:each_pair) unless blk
    @table.each_pair(&blk)
    self
  end
  def dig(name, *rest)
    v = @table[name.to_sym]
    rest.empty? || v.nil? ? v : v.dig(*rest)
  end
  def delete_field(name)
    @table.delete(name.to_sym) { raise NameError, "no field '#{name}' in #{self}" }
  end
  def respond_to_missing?(name, priv = false)
    n = name.to_s.chomp("=").to_sym
    @table.key?(n) || super
  end
  def method_missing(name, *args)
    s = name.to_s
    if s.end_with?("=")
      raise ArgumentError, "wrong number of arguments (#{args.size} for 1)" unless args.size == 1
      @table[s.chomp("=").to_sym] = args[0]
    elsif args.empty?
      @table[name]
    else
      super
    end
  end
  def ==(other) = other.is_a?(OpenStruct) && to_h == other.to_h
  def eql?(other) = other.is_a?(OpenStruct) && to_h.eql?(other.to_h)
  def hash = @table.hash
  def inspect = "#<OpenStruct #{@table.map { |k, v| "#{k}=#{v.inspect}" }.join(', ')}>"
  alias to_s inspect
end
