#ifndef D878UV2_CODEPLUG_HH
#define D878UV2_CODEPLUG_HH

#include <QDateTime>

#include "d878uv_codeplug.hh"
#include "signaling.hh"

class Channel;
class DMRContact;
class Zone;
class RXGroupList;
class ScanList;
class GPSSystem;


/** Represents the device specific binary codeplug for Anytone AT-D878UVII radios.
 *
 * This class implements differences to the AT-D878UV codeplug, including the contact ID<->Index
 * map address and button programming memory offsets.
 *
 * @ingroup d878uv2 */
class D878UV2Codeplug : public D878UVCodeplug
{
  Q_OBJECT

protected:
  /** Hidden constructor. */
  explicit D878UV2Codeplug(const QString &label, QObject *parent = nullptr);

public:
  /** Empty constructor. */
  explicit D878UV2Codeplug(QObject *parent = nullptr);

protected:
  void allocateContacts();
  bool encodeContacts(const Flags &flags, Context &ctx, const ErrorStack &err=ErrorStack());

  bool encodeGeneralSettings(const Flags &flags, Context &ctx, const ErrorStack &err=ErrorStack());
  bool decodeGeneralSettings(Context &ctx, const ErrorStack &err=ErrorStack());
  bool linkGeneralSettings(Context &ctx, const ErrorStack &err=ErrorStack());

protected:
  /** Internal used offsets within the codeplug. */
  struct Offset: public D878UVCodeplug::Offset {
    /// @cond DO_NOT_DOCUMENT
    static constexpr unsigned int contactIdTable()       { return 0x04800000; }
    /// @endcond
  };

  /** Represents the actual general settings element within the binary codeplug.
   * Overrides button programming offsets which differ from AT-D878UV. */
  class GeneralSettingsElement: public D878UVCodeplug::GeneralSettingsElement
  {
  protected:
    /** Internal used offsets within the general settings element. */
    struct Offset : public D878UVCodeplug::GeneralSettingsElement::Offset {
      /// @name Button Programming Offsets
      /// AT-D878UVII button offsets differ significantly from AT-D878UV
      //@{
      static constexpr unsigned int progFuncKeyAShort() { return 0x0010; } ///< PF1 short
      static constexpr unsigned int progFuncKeyBShort() { return 0x0011; } ///< PF2 short
      static constexpr unsigned int progFuncKeyCShort() { return 0x0012; } ///< PF3 short
      static constexpr unsigned int progFuncKey1Short() { return 0x0013; } ///< P1 short
      static constexpr unsigned int progFuncKey2Short() { return 0x0014; } ///< P2 short
      static constexpr unsigned int progFuncKeyALong()  { return 0x0015; } ///< PF1 long (PF1=Off stored here)
      static constexpr unsigned int progFuncKey1Long()  { return 0x0041; } ///< P1 long (P1=Call stored here)
      static constexpr unsigned int progFuncKeyBLong()  { return 0x0042; } ///< PF2 long
      static constexpr unsigned int progFuncKeyCLong()  { return 0x0043; } ///< PF3 long
      static constexpr unsigned int progFuncKey2Long()  { return 0x0045; } ///< P2 long
      //@}
    };

  public:
    /** Constructor from address. */
    GeneralSettingsElement(uint8_t *ptr);
    /** Constructor from address and size. */
    GeneralSettingsElement(uint8_t *ptr, unsigned size);
    /** Destructor. */
    virtual ~GeneralSettingsElement();
  };
};

#endif // D878UVCODEPLUG_HH
