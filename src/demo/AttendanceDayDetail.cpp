#include <mup/html.h>

#include <algorithm>
#include <string>
#include <vector>

std::string StatusBadge(std::string label, std::string tone);

// GET demo/attendance/day/{date}
std::string AttendanceDayDetail(std::string date, std::string currentRole) {
    using namespace mup::html;

    struct Record {
        std::string id;
        std::string name;
        std::string role;
        std::string branch;
        std::string checkIn;
        std::string checkOut;
        std::string status;
        std::string note;
    };
    std::vector<Record> records = {
        {"EMP-018",
         "Rani Amelia",              "Branch Staff",
         "Dago",                                              "08:57 WIB",
         "Sedang bekerja",                                                                   "Hadir",
         "Check-in tercatat di area cabang."                                                                                          },
        {"EMP-024", "Nadia Putri",   "Branch Staff",  "Dago", "08:42 WIB", "17:12 WIB",      "Hadir",     "Serah terima meja layanan."},
        {"EMP-031", "Dimas Saputra", "Branch Staff",  "Dago", "09:08 WIB", "Sedang bekerja", "Terlambat", "Kendala lalu lintas."      },
        {"EMP-001", "Budi Santoso",  "Branch Leader", "Dago", "08:31 WIB", "Sedang bekerja", "Hadir",     "Check-in Branch Leader."   },
        {"EMP-046",
         "Arif Hidayat",             "Branch Staff",
         "Buah Batu",                                         "08:50 WIB",
         "Sedang bekerja",                                                                   "Hadir",
         "Check-in di cabang Buah Batu."                                                                                              },
        {"EMP-100",
         "Mira Pratama",             "Management",
         "Kantor pusat",                                      "08:12 WIB",
         "Sedang bekerja",                                                                   "Hadir",
         "Check-in kantor pusat."                                                                                                     }
    };
    if (currentRole == "Branch Staff") {
        records.erase(
            std::remove_if(records.begin(), records.end(), [](const Record &record) { return record.id != "EMP-018"; }),
            records.end()
        );
    } else if (currentRole == "Branch Leader") {
        records.erase(
            std::remove_if(
                records.begin(),
                records.end(),
                [](const Record &record) {
                    return record.branch != "Dago" || (record.role != "Branch Staff" && record.role != "Branch Leader");
                }
            ),
            records.end()
        );
    }

    const bool weekend = date.ends_with("-07") || date.ends_with("-08") || date.ends_with("-14") || date.ends_with("-15") ||
                         date.ends_with("-21") || date.ends_with("-22") || date.ends_with("-28") || date.ends_with("-29");
    if (weekend)
        records.clear();

    std::string rows;
    for (const auto &record : records) {
        const std::string tone = record.status == "Terlambat" ? "amber" : record.status == "Absen" ? "red" : "green";
        rows += article<>(
            (class_ = "attendance-detail-row", mup::RuntimeAttr{"data-id=\"" + record.id + "\""}),
            div_<(class_ = "attendance-detail-heading")>(strong<>{record.name}, StatusBadge(record.status, tone)),
            div_<(class_ = "attendance-detail-meta")>(span<>{"Peran: " + record.role}, span<>{"Cabang: " + record.branch}),
            div_<(class_ = "attendance-detail-meta")>(
                span<>{"Check-in: " + record.checkIn}, span<>{"Check-out: " + record.checkOut}
            ),
            p<(class_ = "attendance-detail-note")>{"Catatan: " + record.note}
        );
    }

    if (rows.empty()) {
        rows = div_<(class_ = "attendance-no-record")>(
            weekend ? "Tidak ada jadwal pada hari libur/akhir pekan. Ini bukan catatan absen."
                    : "Tidak ada catatan kehadiran yang berlaku untuk tanggal ini."
        );
    }

    std::string noteEditor;
    if (currentRole == "Management" && !weekend) {
        noteEditor = form<>(
            (class_    = "attendance-note-form",
             hx_patch  = "demo/attendance/note",
             hx_target = "#selected-day",
             hx_swap   = "innerHTML"),
            input<(type = "hidden", name_ = "date")>(value = date),
            select_<(class_ = "select", name_ = "employeeId")>(
                option<(value = "EMP-018")>{"Rani Amelia"},
                option<(value = "EMP-024")>{"Nadia Putri"},
                option<(value = "EMP-031")>{"Dimas Saputra"},
                option<(value = "EMP-001")>{"Budi Santoso"},
                option<(value = "EMP-100")>{"Mira Pratama"}
            ),
            input<(class_ = "input", type = "text", name_ = "note", maxlength = "500", placeholder = "Catatan kehadiran")>,
            button<(class_ = "btn secondary sm", type = "submit")>{"Simpan catatan"}
        );
    }

    return aside<(id = "selected-day", class_ = "card selected-day-panel")>(
        header<(class_ = "card-head")>(
            div_<>(span<(class_ = "eyebrow")>{"DETAIL ABSENSI"}, h3<>{date}),
            span<(class_ = "spacer")>{},
            StatusBadge(weekend ? "Tidak dijadwalkan" : "Rekap demo", weekend ? "gray" : "blue")
        ),
        div_<(class_ = "card-body")>(
            h4<(class_ = "panel-subhead")>{"Check-in, check-out, status, dan catatan"},
            div_<(class_ = "schedule-list")>{rows},
            noteEditor
        )
    );
}
