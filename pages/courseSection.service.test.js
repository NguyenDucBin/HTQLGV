const {
  saveCourseSection,
  deleteCourseSection
} = require("./courseSection.service");

describe("UC1.1 – Thêm / Sửa lớp học phần", () => {
  const mockState = {
    courseSections: [{ id: "CS01", sectionCode: "CODE_EXIST" }],
    currentId: null
  };

  test("TC1 – Trùng mã sectionCode", () => {
    expect(() =>
      saveCourseSection(
        { sectionCode: "CODE_EXIST", studentCount: 30, classCount: 2 },
        mockState
      )
    ).toThrow("sectionCode");
  });

  test("TC2 – studentCount < 0", () => {
    expect(() =>
      saveCourseSection(
        { sectionCode: "CODE_NEW", studentCount: -1, classCount: 2 },
        mockState
      )
    ).toThrow("Sĩ số");
  });

  test("TC3 – classCount > 50", () => {
    expect(() =>
      saveCourseSection(
        { sectionCode: "CODE_NEW", studentCount: 30, classCount: 100 },
        mockState
      )
    ).toThrow("Số lượng lớp");
  });

  test("TC4 – Dữ liệu hợp lệ (Thêm/Sửa thành công)", () => {
    const result = saveCourseSection(
      { sectionCode: "CODE_NEW", studentCount: 30, classCount: 2 },
      mockState
    );
    expect(result).toBe("SUCCESS");
  });
});

